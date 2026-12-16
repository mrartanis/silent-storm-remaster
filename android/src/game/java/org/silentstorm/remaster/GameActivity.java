package org.silentstorm.remaster;

import android.os.Bundle;
import android.system.ErrnoException;
import android.system.Os;
import android.util.Log;

import org.libsdl.app.SDLActivity;

/** Runs the native game from the data folder chosen in {@link LauncherActivity}. */
public class GameActivity extends SDLActivity {
    static final String EXTRA_DATA_DIRECTORY = "org.silentstorm.remaster.DATA_DIRECTORY";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // The native thread starts later and reads this before changing to the folder.
        // A recreated activity keeps its launch intent, so the folder survives process death.
        String data = getIntent().getStringExtra(EXTRA_DATA_DIRECTORY);
        if (data != null) {
            try {
                Os.setenv("S2_GAME_DATA_DIR", data, true);
            } catch (ErrnoException error) {
                Log.e("SilentStorm", "Cannot pass the data folder to the game", error);
            }
        }
        super.onCreate(savedInstanceState);
    }
}
