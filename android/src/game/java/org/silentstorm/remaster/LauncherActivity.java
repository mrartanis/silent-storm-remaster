package org.silentstorm.remaster;

import android.Manifest;
import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageManager;
import android.content.res.ColorStateList;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.StateListDrawable;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.provider.Settings;
import android.text.Editable;
import android.text.InputType;
import android.text.TextWatcher;
import android.util.TypedValue;
import android.view.View;
import android.view.WindowInsets;
import android.view.inputmethod.EditorInfo;
import android.widget.Button;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import org.libsdl.app.R;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;

/** Chooses the folder with the user's Silent Storm 1.2 data before starting the game. */
public class LauncherActivity extends Activity {
    private static final String[] DATA_FILES = {"game.db", "start.cfg", "tree.mma"};
    private static final String[] DATA_DIRECTORIES = {"cfg", "res", "scripts"};
    /** Saves and settings live beside the data so that reinstalling the app keeps them. */
    static final String USER_DIRECTORY = "user";
    private static final String PREFERENCES = "launcher";
    private static final String PREFERENCE_DATA = "dataDirectory";
    private static final int PICK_FOLDER = 1;
    private static final int LEGACY_PERMISSION = 2;

    private EditText path;
    private TextView status;
    private Button access;
    private Button play;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        // A launcher intent can land on top of a running game when the task was started by
        // another route; return to that game instead of offering a second one.
        Intent intent = getIntent();
        if (!isTaskRoot() && Intent.ACTION_MAIN.equals(intent.getAction())
                && intent.hasCategory(Intent.CATEGORY_LAUNCHER)) {
            finish();
            return;
        }
        setContentView(layout());
        path.setText(getPreferences().getString(PREFERENCE_DATA, defaultDirectory().getPath()));
    }

    @Override
    protected void onResume() {
        super.onResume();
        refresh(); // Access may have been granted in system settings meanwhile.
    }

    private static final int INK = 0xFF0D0908;
    private static final int MUTED = 0xFFCBB59C;

    // Mirrors the desktop launcher's hero: artwork on the right fading into a dark panel.
    private View layout() {
        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(INK);

        ImageView art = new ImageView(this);
        art.setImageResource(R.drawable.launcher_art);
        art.setScaleType(ImageView.ScaleType.CENTER_CROP);
        root.addView(art, new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

        GradientDrawable shade = new GradientDrawable(GradientDrawable.Orientation.LEFT_RIGHT,
            new int[] {INK, INK, 0xDD0D0908, 0x060D0908});
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q)
            shade.setColors(new int[] {INK, INK, 0xDD0D0908, 0x060D0908}, new float[] {0f, 0.34f, 0.46f, 0.7f});
        View shadeView = new View(this);
        shadeView.setBackground(shade);
        root.addView(shadeView, new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

        int padding = dp(24);
        LinearLayout column = new LinearLayout(this);
        column.setOrientation(LinearLayout.VERTICAL);
        column.setPadding(padding, padding, padding, padding);

        TextView kicker = text("NIVAL  /  2003", 13, 0xFFD29850);
        kicker.setTypeface(Typeface.DEFAULT_BOLD);
        column.addView(kicker);
        TextView title = text("SILENT STORM", 40, 0xFFFFD27A);
        title.setTypeface(Typeface.create(Typeface.DEFAULT, Typeface.BOLD));
        column.addView(title);
        TextView remaster = text("R E M A S T E R  /  UNOFFICIAL", 15, 0xFFEDAA51);
        remaster.setTypeface(Typeface.DEFAULT_BOLD);
        column.addView(remaster);
        column.addView(text(getString(R.string.launcher_data_hint), 14, MUTED), spaced(20));

        path = new EditText(this);
        path.setSingleLine(true);
        path.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        path.setImeOptions(EditorInfo.IME_ACTION_DONE | EditorInfo.IME_FLAG_NO_EXTRACT_UI);
        path.setTextSize(TypedValue.COMPLEX_UNIT_SP, 15);
        path.setTextColor(0xFFEAD8BE);
        path.setPadding(dp(10), dp(8), dp(10), dp(8));
        path.setBackground(box(0xFF120E0C, 0xFF493122));
        path.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int start, int count, int after) {}
            @Override public void onTextChanged(CharSequence s, int start, int before, int count) {}
            @Override public void afterTextChanged(Editable s) { refresh(); }
        });
        column.addView(path, spaced(8));

        status = text("", 14, MUTED);
        column.addView(status, spaced(8));

        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        Button choose = button(R.string.launcher_choose_folder, false);
        choose.setOnClickListener(v -> chooseFolder());
        access = button(R.string.launcher_grant_access, false);
        access.setOnClickListener(v -> requestAccess());
        play = button(R.string.launcher_play, true);
        play.setOnClickListener(v -> start());
        buttons.addView(play);
        buttons.addView(access);
        buttons.addView(choose);
        column.addView(buttons, spaced(16));

        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        scroll.addView(column);
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.HORIZONTAL);
        panel.addView(scroll, new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.MATCH_PARENT, 0.6f));
        panel.addView(new View(this), new LinearLayout.LayoutParams(0, 0, 0.4f));
        root.addView(panel, new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

        // Android 15 draws apps edge to edge; keep the controls clear of system bars and cutouts.
        panel.setOnApplyWindowInsetsListener((view, insets) -> {
            int left, top, right, bottom;
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                Insets bars = insets.getInsets(
                    WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
                left = bars.left; top = bars.top; right = bars.right; bottom = bars.bottom;
            } else {
                left = insets.getSystemWindowInsetLeft(); top = insets.getSystemWindowInsetTop();
                right = insets.getSystemWindowInsetRight(); bottom = insets.getSystemWindowInsetBottom();
            }
            view.setPadding(left, top, right, bottom);
            return insets;
        });
        return root;
    }

    private TextView text(String value, int sp, int color) {
        TextView view = new TextView(this);
        view.setText(value);
        view.setTextSize(TypedValue.COMPLEX_UNIT_SP, sp);
        view.setTextColor(color);
        return view;
    }

    private GradientDrawable box(int fill, int border) {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColor(fill);
        drawable.setStroke(dp(1), border);
        drawable.setCornerRadius(dp(2));
        return drawable;
    }

    /** Desktop launcher colors: an amber primary button and dark bronze secondary ones. */
    private Button button(int label, boolean primary) {
        Button button = new Button(this);
        button.setText(label);
        button.setAllCaps(false);
        button.setStateListAnimator(null);
        button.setTypeface(Typeface.DEFAULT_BOLD);
        button.setTextSize(TypedValue.COMPLEX_UNIT_SP, primary ? 17 : 14);
        button.setPadding(dp(primary ? 28 : 14), dp(8), dp(primary ? 28 : 14), dp(8));
        StateListDrawable background = new StateListDrawable();
        GradientDrawable enabled = primary
            ? new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM, new int[] {0xFFF1BF6A, 0xFFD58A37})
            : box(0xFF2B1C13, 0xFF815835);
        enabled.setStroke(dp(1), primary ? 0xFFFFCF80 : 0xFF815835);
        enabled.setCornerRadius(dp(2));
        GradientDrawable pressed = box(primary ? 0xFFCB8033 : 0xFF1D130E, primary ? 0xFFFFE6B4 : 0xFFC78849);
        GradientDrawable disabled = primary ? box(0xFF342219, 0xFF65452C) : box(0xFF231A14, 0xFF4C3628);
        background.addState(new int[] {-android.R.attr.state_enabled}, disabled);
        background.addState(new int[] {android.R.attr.state_pressed}, pressed);
        background.addState(new int[] {}, enabled);
        button.setBackground(background);
        button.setTextColor(new ColorStateList(
            new int[][] {{-android.R.attr.state_enabled}, {}},
            new int[] {0xFFBCA183, primary ? 0xFF1A0D06 : 0xFFF2D8B4}));
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
        params.setMarginEnd(dp(10));
        button.setLayoutParams(params);
        return button;
    }

    private LinearLayout.LayoutParams spaced(int top) {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
        params.topMargin = dp(top);
        return params;
    }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }

    private SharedPreferences getPreferences() {
        return getSharedPreferences(PREFERENCES, MODE_PRIVATE);
    }

    /** Earlier versions read data only from the app's own external folder; keep it if it is used. */
    private File defaultDirectory() {
        File own = getExternalFilesDir(null);
        if (own != null && missing(own).isEmpty()) return own;
        return new File(Environment.getExternalStorageDirectory(), "SilentStorm");
    }

    private File selected() {
        return new File(path.getText().toString().trim());
    }

    private static List<String> missing(File directory) {
        List<String> names = new ArrayList<>();
        for (String name : DATA_FILES)
            if (!new File(directory, name).isFile()) names.add(name);
        for (String name : DATA_DIRECTORIES)
            if (!new File(directory, name).isDirectory()) names.add(name);
        return names;
    }

    private boolean ownFolder(File directory) {
        File own = getExternalFilesDir(null);
        try {
            return own != null && (directory.getCanonicalPath() + "/")
                .startsWith(own.getParentFile().getCanonicalPath() + "/");
        } catch (IOException error) {
            return false;
        }
    }

    private boolean hasStorageAccess() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R)
            return Environment.isExternalStorageManager();
        return checkSelfPermission(Manifest.permission.WRITE_EXTERNAL_STORAGE)
            == PackageManager.PERMISSION_GRANTED;
    }

    private void refresh() {
        if (path == null) return;
        File directory = selected();
        boolean accessNeeded = !ownFolder(directory) && !hasStorageAccess();
        access.setVisibility(accessNeeded ? View.VISIBLE : View.GONE);
        List<String> absent = accessNeeded ? null : missing(directory);
        if (accessNeeded) {
            status.setText(R.string.launcher_status_no_access);
        } else if (!directory.isAbsolute() || !directory.isDirectory()) {
            status.setText(R.string.launcher_status_no_folder);
        } else if (!absent.isEmpty()) {
            status.setText(R.string.launcher_status_missing);
        } else {
            status.setText(R.string.launcher_status_ready);
        }
        play.setEnabled(absent != null && directory.isAbsolute() && absent.isEmpty());
    }

    private void requestAccess() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            try {
                startActivity(new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
                    Uri.parse("package:" + getPackageName())));
            } catch (ActivityNotFoundException error) {
                startActivity(new Intent(Settings.ACTION_MANAGE_ALL_FILES_ACCESS_PERMISSION));
            }
        } else {
            requestPermissions(new String[] {Manifest.permission.READ_EXTERNAL_STORAGE,
                Manifest.permission.WRITE_EXTERNAL_STORAGE}, LEGACY_PERMISSION);
        }
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] results) {
        super.onRequestPermissionsResult(requestCode, permissions, results);
        refresh();
    }

    private void chooseFolder() {
        try {
            startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), PICK_FOLDER);
        } catch (ActivityNotFoundException error) {
            status.setText(R.string.launcher_status_no_picker);
        }
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != PICK_FOLDER || resultCode != RESULT_OK || data == null || data.getData() == null)
            return;
        File folder = folderOf(data.getData());
        if (folder != null) path.setText(folder.getPath());
        else status.setText(R.string.launcher_status_unsupported_folder);
    }

    /** The engine opens files by path, so map a picked tree back to its storage path. */
    private static File folderOf(Uri tree) {
        if (!"com.android.externalstorage.documents".equals(tree.getAuthority())) return null;
        String document = DocumentsContract.getTreeDocumentId(tree);
        int colon = document.indexOf(':');
        if (colon < 0) return null;
        String volume = document.substring(0, colon);
        String relative = document.substring(colon + 1);
        File root = "primary".equalsIgnoreCase(volume)
            ? Environment.getExternalStorageDirectory() : new File("/storage", volume);
        return relative.isEmpty() ? root : new File(root, relative);
    }

    private void start() {
        File directory;
        try {
            // The engine refuses symbolic links such as /sdcard in its user data path.
            directory = selected().getCanonicalFile();
        } catch (IOException error) {
            status.setText(R.string.launcher_status_no_folder);
            return;
        }
        File user = new File(directory, USER_DIRECTORY);
        if (!(user.isDirectory() || user.mkdirs()) || !user.canWrite()) {
            status.setText(getString(R.string.launcher_status_user_folder, user.getPath()));
            return;
        }
        getPreferences().edit().putString(PREFERENCE_DATA, directory.getPath()).apply();
        Intent game = new Intent(this, GameActivity.class);
        game.putExtra(GameActivity.EXTRA_DATA_DIRECTORY, directory.getPath());
        startActivity(game);
        finish();
    }
}
