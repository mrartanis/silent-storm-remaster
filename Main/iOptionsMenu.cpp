#include "StdAfx.h"
#include "Gfx.h"
#include "GInit.h"
#include "GAutoDetect.h"
#include "iMain.h"
#include "G2DView.h"
#include "..\MiscDll\Commands.h"
#include "..\Misc\StrProc.h"
#include "..\Input\Bind.h"
#include "..\DBFormat\DataFormat.h"
#include "..\DBFormat\DataInterface.h"
#include "Interface.h"
#include "iCommonUI.h"
#include "iSaveManager.h"
#include "..\FileIO\PortableUserPaths.h"
#include "..\FileIO\WindowsSaveNames.h"
#include "iOptionsMenu.h"
#include "iMission.h"
#include "DisplayOptions.h"
#include "../Game/Platform.h"
////////////////////////////////////////////////////////////////////////////////////////////////////
namespace NUI
{
////////////////////////////////////////////////////////////////////////////////////////////////////
const int
	N_SLIDER_STEPS = 100;
////////////////////////////////////////////////////////////////////////////////////////////////////
// Config <-> checkbox helpers (the release free fns @0x2299d0 / @0x229a50).  Shared by the gameplay
// and controls option screens: write a checkbox's state into a config var (1/0) and read it back.
// Guarded against a missing control (our 32MB game.db may not ship every retail checkbox).
////////////////////////////////////////////////////////////////////////////////////////////////////
// Runtime list indices retain arbitrary dimensions, including 5K/8K.
static vector<NGfx::SVideoMode> modernModes;
static int EncodeVideoModeID(int w, int h) {
	for (int i=0; i<(int)modernModes.size(); ++i)
		if (modernModes[i].nXSize==w && modernModes[i].nYSize==h) return i;
	modernModes.push_back(NGfx::SVideoMode(w,h,32,NGfx::WINDOWED));
	return (int)modernModes.size()-1;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
static void UpdateConfig( CCheckButton *pButton, const string &szVar )
{
	if ( IsValid( pButton ) )
		NGlobal::SetVar( szVar, NGlobal::CValue( pButton->IsChecked() ? 1.0f : 0.0f ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
static void UpdateUIElement( CCheckButton *pButton, const string &szVar )
{
	// v1.2 @0x229a50: integer truth test via the new CValue::GetInt (FISTP round-to-nearest) --
	// any var value rounding to a nonzero int now checks the box (was GetFloat() == 1.0f exactly).
	if ( IsValid( pButton ) )
		pButton->SetChecked( NGlobal::GetVar( szVar ).GetInt() != 0 );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CComplexSlider  --  the INNER slider widget (the retail "slider" control inside a CComplexScroll).
// Reshaped to match the release (.\release\iOptionsMenu.obj): now derives CSlider (was the dev's
// CComplexTextSlider:CSlider) and merges the progress bar + the per-frame text update that the dev did
// in the outer widget's UpdateControls. reg id 0xB0815155 (the release's CComplexSlider id).
////////////////////////////////////////////////////////////////////////////////////////////////////
class CComplexSlider: public CSlider
{
	OBJECT_BASIC_METHODS(CComplexSlider)
private:
	ZDATA_(CSlider)
	CPtr<CText> pText;
	CPtr<CProgressBar> pProgress;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CSlider*)this); f.Add(2,&pText); f.Add(3,&pProgress); return 0; }

public:
	CComplexSlider() {}
	CComplexSlider( const SWindowInfo &sInfo );

	bool ProcessMessage( const SEvent &sEvent );
	void Draw( const STime &sTime, NGScene::I2DGameView *pView );   // @0x221870 (release-added)
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CComplexSlider::CComplexSlider( const SWindowInfo &sInfo ):
	CSlider( sInfo )
{
	SetStyle( 0x100, true );   // the higher STYLE flag the release SetStyle(0x100,true) sets (above the named enum)
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CComplexSlider::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		pText = new CText( sEvent.pLoader->GetControl( "slider" ) );
		break;
	case EVENT_TEMPLATELOADCOMPLETE:
		pProgress = GetUIWindow<CProgressBar>( this, "progress" );
		break;
	}

	return CSlider::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// Draw @0x221870 -- show the value as text + drive the progress bar (the dev's UpdateText + UpdateControls fused).
////////////////////////////////////////////////////////////////////////////////////////////////////
void CComplexSlider::Draw( const STime &sTime, NGScene::I2DGameView *pView )
{
	if ( IsValid( pText ) )
	{
		WCHAR wsBuffer[256];
		swprintf( wsBuffer, sizeof(wsBuffer) / sizeof(wsBuffer[0]), L"<font face=Courier size=18pt><center>%d", GetValue() );
		pText->SetText( GetDBString( 4404 ) + wsBuffer );
	}
	if ( IsValid( pProgress ) && GetMaxValue() != 0 )
		pProgress->SetValue( ( float( GetValue() ) / GetMaxValue() ) * 0.9f + 0.1f );

	CWindow::Draw( sTime, pView );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CComplexScroll  --  the OUTER scroll widget (the retail "sensitivity"/"volume" control: a row of
// plus/minus buttons around an inner CComplexSlider).  Reshaped to match the release: derives CScroll
// (was the dev's CComplexSlider:CWindow); the +/- buttons live here, the slider+progress+text moved into
// the inner CComplexSlider.  reg id 0xB0815156 (the release's CComplexScroll id; was dev CComplexTextSlider).
// Keeps a float 0..1 ratio GetValue/SetValue (hiding CScroll's int API) so the option panels need only a
// type rename -- the inner CSlider value maps to/from the ratio via CScroll's int getters.
////////////////////////////////////////////////////////////////////////////////////////////////////
class CComplexScroll: public CScroll
{
	OBJECT_BASIC_METHODS(CComplexScroll)
private:
	ZDATA_(CScroll)
	CObj<CHoverButton> pPlus;
	CObj<CHoverButton> pMinus;
	CObj<CComplexSlider> pSlider;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CScroll*)this); f.Add(2,&pPlus); f.Add(3,&pMinus); f.Add(4,&pSlider); return 0; }

public:
	CComplexScroll() {}
	CComplexScroll( const SWindowInfo &sInfo );

	float GetValue();           // 0..1 ratio (hides CScroll::GetValue int)
	void SetValue( float fVal );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CComplexScroll::CComplexScroll( const SWindowInfo &sInfo ):
	CScroll( sInfo )
{
	SetStyle( 0x100, true );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
float CComplexScroll::GetValue()
{
	int nMax = CScroll::GetMaxValue();
	return ( nMax != 0 ) ? float( CScroll::GetValue() ) / nMax : 0.0f;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void CComplexScroll::SetValue( float fVal )
{
	CScroll::SetValue( Float2Int( CScroll::GetMaxValue() * fVal ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CComplexScroll::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			// The inner slider is created as the "slider" child so CScroll::ProcessMessage's
			// GetUIWindow<CSlider>(this,"slider") binds to it (CComplexSlider IS-A CSlider); the +/-
			// buttons are wrapped from this scroll's nested template controls.
			pPlus = new CHoverButton( sEvent.pLoader->GetControl( "plus" ) );
			pMinus = new CHoverButton( sEvent.pLoader->GetControl( "minus" ) );
			pSlider = new CComplexSlider( sEvent.pLoader->GetControl( "slider" ) );

			pPlus->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4418 ) );
			pPlus->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4418 ) );
			pMinus->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4419 ) );
			pMinus->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4419 ) );
			break;
		}
	}

	return CScroll::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CComplexComboBox
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
CComplexComboBox::CComplexComboBox( const SWindowInfo &sInfo ):
	CComboBox( sInfo )
{
	// retail ctor @0x1c2f10 seeds the four state fonts itself (note DISABLED = 21059, a greyed font)
	SetStateInfo( STATE_NORMAL, SInfo( NUI::GetDBString( 4402 ) ) );
	SetStateInfo( STATE_HILIGHTED, SInfo( NUI::GetDBString( 4401 ) ) );
	SetStateInfo( STATE_SELECTED, SInfo( NUI::GetDBString( 4402 ) ) );
	SetStateInfo( STATE_DISABLED, SInfo( NUI::GetDBString( 21059 ) ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CComplexComboBox::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pDropDown = new CHoverButton( sEvent.pLoader->GetControl( "drop_list" ) );

			pDropDown->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4429 ) );
			pDropDown->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4429 ) );
			break;
		}
	}

	return CComboBox::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// COptionsUI
////////////////////////////////////////////////////////////////////////////////////////////////////
class COptionsUI: public CWindow
{
	OBJECT_NOCOPY_METHODS(COptionsUI)
private:
	ZDATA_(CWindow)
	NGame::EOptionsScreen eScreen;
	// The release DROPPED the dev pClose (the close cross moved out to the CEmptyOptionsUI shell, a5dll
	// 2c70b6a) and ADDED a 5th "profiles" tab. operator& tags shift: video/audio are now 3/4, profiles 5.
	CObj<CHoverButton> pVideoOptions;
	CObj<CHoverButton> pAudioOptions;
	CObj<CHoverButton> pProfileOptions;
	CObj<CHoverButton> pGamePlayOptions;
	CObj<CHoverButton> pControlsOptions;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CWindow*)this); f.Add(2,&eScreen); f.Add(3,&pVideoOptions); f.Add(4,&pAudioOptions); f.Add(5,&pProfileOptions); f.Add(6,&pGamePlayOptions); f.Add(7,&pControlsOptions); return 0; }

public:
	COptionsUI() {}
	COptionsUI( const SWindowInfo &sInfo, NGame::EOptionsScreen eScreen = NGame::OS_PROFILE );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
COptionsUI::COptionsUI( const SWindowInfo &sInfo, NGame::EOptionsScreen _eScreen ):
	CWindow( sInfo ), eScreen( _eScreen )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool COptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pVideoOptions = new CHoverButton( sEvent.pLoader->GetControl( "video" ) );
			pAudioOptions = new CHoverButton( sEvent.pLoader->GetControl( "audio" ) );
			pProfileOptions = new CHoverButton( sEvent.pLoader->GetControl( "profiles" ) );
			pGamePlayOptions = new CHoverButton( sEvent.pLoader->GetControl( "gameplay" ) );
			pControlsOptions = new CHoverButton( sEvent.pLoader->GetControl( "controls" ) );

			pVideoOptions->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4382 ) );
			pVideoOptions->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4382 ) );
			pAudioOptions->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4383 ) );
			pAudioOptions->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4383 ) );
			pProfileOptions->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 19824 ) );
			pProfileOptions->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 19824 ) );
			pGamePlayOptions->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4384 ) );
			pGamePlayOptions->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4384 ) );
			pControlsOptions->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4385 ) );
			pControlsOptions->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4385 ) );
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			switch( eScreen )
			{
			case NGame::OS_PROFILE:
				GetUIWindow<CImage>( this, "profilesmark" )->SetStyle( STYLE_VISIBLE, true );
				break;
			case NGame::OS_VIDEO:
				GetUIWindow<CImage>( this, "videomark" )->SetStyle( STYLE_VISIBLE, true );
				break;
			case NGame::OS_AUDIO:
				GetUIWindow<CImage>( this, "audiomark" )->SetStyle( STYLE_VISIBLE, true );
				break;
			case NGame::OS_GAMEPLAY:
				GetUIWindow<CImage>( this, "gameplaymark" )->SetStyle( STYLE_VISIBLE, true );
				break;
			case NGame::OS_CONTROLS:
				GetUIWindow<CImage>( this, "controlsmark" )->SetStyle( STYLE_VISIBLE, true );
				break;
			}
			break;
		}
	}

	return CWindow::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CEmptyOptionsUI
////////////////////////////////////////////////////////////////////////////////////////////////////
class CEmptyOptionsUI: public CWindow
{
	OBJECT_NOCOPY_METHODS(CEmptyOptionsUI)
private:
	ZDATA_(CWindow)
	SCursorInfo sCursor;
	CObj<COptionsUI> pBase;
	NGame::EOptionsScreen eScreen;
public:
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CWindow*)this); f.Add(2,&sCursor); f.Add(3,&pBase); f.Add(4,&pCloseButton); f.Add(5,&eScreen); return 0; }
	CObj<CFlashButton> pCloseButton;

public:
	CEmptyOptionsUI() {}
	CEmptyOptionsUI( const SWindowInfo &sInfo, NGame::EOptionsScreen _eScreen = NGame::OS_PROFILE );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CEmptyOptionsUI::CEmptyOptionsUI( const SWindowInfo &sInfo, NGame::EOptionsScreen _eScreen ):
	CWindow( sInfo ), eScreen( _eScreen )
{
	// The options page uses its authored pen cursor.
	sCursor = SCursorInfo( NDb::GetUICursor( 1 ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CEmptyOptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_MOUSEMOVE:
		{
			GetInterface()->SetCursorInfo( sCursor );
			break;
		}
	case EVENT_TEMPLATELOAD:
		{
			pBase = new COptionsUI( sEvent.pLoader->GetControl( "base" ), eScreen );
			// The close cross lives on the OUTER options shell (this container), NOT inside "base":
			// the dev COptionsUI built pClose from GetControl("cancel") on "base", where the retail
			// container has no such control ("control cancel in container base not found") -> dead cross.
			// The release builds it here as a CFlashButton from this shell's "cancel" control (where
			// the retail container actually ships it); its "cancel"-id action fires bindClose -> CICExitModal.
			pCloseButton = new CFlashButton( sEvent.pLoader->GetControl( "cancel" ) );
			break;
		}
	}

	return CWindow::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// Resolution <-> config glue (retail @0x220d30/@0x220e30).  Retail's id is width|(gfx_16bit_mode
// <<16); dev uses the widescreen WxH-packed id and the "WxH" string var (16-bit modes not plumbed).
////////////////////////////////////////////////////////////////////////////////////////////////////
static int GetCurrentResolution()
{
	int nModeX = 1024, nModeY = 768;
	NGScene::GetConfiguredVideoMode( &nModeX, &nModeY );
	return EncodeVideoModeID( nModeX, nModeY );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
static void SetCurrentResolution( int nMode )
{
	WCHAR wsMode[64];
	if (nMode < 0 || nMode >= (int)modernModes.size()) return;
	swprintf( wsMode, sizeof(wsMode) / sizeof(wsMode[0]), L"%dx%d", modernModes[nMode].nXSize, modernModes[nMode].nYSize );
	NGlobal::SetVar( "gfx_resolution", wstring( wsMode ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// Reuse the shipped combo artwork,
// but replace the obsolete quality controls and labels without editing game.db.
static const wchar_t* VideoText(const wchar_t* english, const wchar_t* russian)
{
	const wstring& caption=GetDBString(4382);
	for(wchar_t c:caption) if(c>=0x400 && c<=0x4ff) return russian;
	return english;
}
#if defined(__ANDROID__)
static constexpr const char* antialiasingVar="android_msaa";
#else
static constexpr const char* extraVideoControl="hd_textures";
static constexpr const char* extraVideoVar="gfx_hd_textures";
static constexpr const char* antialiasingVar="gfx_antialiasing";
#endif
static NDb::CUIContainer* MakeVideoOptionsTemplate()
{
	NDb::CUIContainer* original=NDb::GetUIContainer(161);
	NDb::CUIContainer* modern=new NDb::CUIContainer;
	modern->nWidth=original->nWidth; modern->nHeight=original->nHeight;
	for(auto control:original->controls)
	{
		const string& id=control->szID;
		// Keep the book backdrop, but omit the old gamma preview artwork.
		const bool backdrop=control->type==NDb::UI_IMAGE && control->rect.Width()>=original->nWidth/2 &&
			control->rect.Height()>=original->nHeight/2;
		if(backdrop || id=="base" || id=="cancel" || id=="default" || id=="resolution" ||
			id=="quality" || id=="anisotropic_level" || id=="texture_quality" ||
			id=="smoothness" || id=="fsaa_level") modern->controls.push_back(control);
#if !defined(__ANDROID__)
		if(id=="fsaa_level")
		{
			// A separate control reuses the existing artwork and nested combo layout.
			NDb::CUIControl* extra=new NDb::CUIControl;
			extra->type=control->type; extra->szID=extraVideoControl;
			extra->nColor=control->nColor; extra->nDepth=control->nDepth;
			extra->bVisible=control->bVisible; extra->bDefault=false;
			extra->bTopmost=control->bTopmost; extra->bBottommost=control->bBottommost;
			extra->bTransparent=control->bTransparent; extra->rect=control->rect;
			for(int n=0;n<NDb::N_CTRL_SOUNDS;++n)extra->pSounds[n]=control->pSounds[n];
			for(int n=0;n<NDb::N_CTRL_TEXTURES;++n)extra->pTextures[n]=control->pTextures[n];
			for(int n=0;n<NDb::N_CTRL_MODELS;++n)extra->pModels[n]=control->pModels[n];
			extra->pString=control->pString; extra->pContainer=control->pContainer;
			extra->pNestedUIContainer=control->pNestedUIContainer;
			extra->toolTipAnchorType=NDb::UIA_NONE; extra->sToolTipAnchor=control->sToolTipAnchor;
			modern->controls.push_back(extra);
		}
#endif
	}
	return modern;
}
static void AddToggleItems(CComplexComboBox* combo)
{
	combo->AddItem(0,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Off",L"\u0412\u044b\u043a\u043b.")),171);
	combo->AddItem(1,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"On",L"\u0412\u043a\u043b.")),173);
}
class CVideoOptionsUI: public CEmptyOptionsUI
{
	OBJECT_NOCOPY_METHODS(CVideoOptionsUI)
private:
	ZDATA_(CEmptyOptionsUI)
	bool bIgnoreNotify;
	CObj<CHoverButton> pDefault;
	CObj<CComplexComboBox> pAntialiasing;
	CObj<CComplexComboBox> pResolution;
	CObj<CComplexComboBox> pAnisotropicLevel;
	CObj<CComplexComboBox> pFullscreen;
	CObj<CComplexComboBox> pVSync;
	CObj<CComplexComboBox> pShowFPS;
	CObj<CComplexComboBox> pExtraVideo;
#if defined(__ANDROID__)
	CObj<CComplexComboBox> pRenderScale;
	CObj<CComplexComboBox> pGraphics;
#endif
	ZEND int operator&(CStructureSaver& f) { f.Add(1,(CEmptyOptionsUI*)this); f.Add(2,&bIgnoreNotify); f.Add(3,&pDefault); f.Add(8,&pAntialiasing); f.Add(10,&pResolution); f.Add(12,&pAnisotropicLevel); f.Add(13,&pFullscreen); f.Add(14,&pVSync); f.Add(15,&pShowFPS); f.Add(16,&pExtraVideo); return 0; }

	unsigned long long displayRevision = 0;
	bool configInitialized = false; // Combo view children are bound after template loading.
	void RefreshModes();
	void UpdateFromConfig();
	void ArrangeControls();
public:
	bool Update(const STime& time, NGScene::I2DGameView* view);
	CVideoOptionsUI(): bIgnoreNotify(false) {}
	CVideoOptionsUI(const SWindowInfo& info): CEmptyOptionsUI(info,NGame::OS_VIDEO),bIgnoreNotify(false) {}
	bool ProcessMessage(const SEvent& event);
};
void CVideoOptionsUI::RefreshModes()
{
	if(!IsValid(pResolution)) return;
	const bool previous=bIgnoreNotify;
	bIgnoreNotify=true;
	pResolution->RemoveAllItems();
	list<NGfx::SVideoMode> modes;
	NGfx::GetModesList(&modes);
	int configuredWidth,configuredHeight;
	NGScene::GetConfiguredVideoMode(&configuredWidth,&configuredHeight);
	bool found=false;
	for(const auto& mode:modes) if(mode.nXSize==configuredWidth && mode.nYSize==configuredHeight) found=true;
	if(!found && !NGlobal::GetVar("gfx_fullscreen",0).GetInt())
		modes.push_back(NGfx::SVideoMode(configuredWidth,configuredHeight,32,NGfx::WINDOWED));
	modes.sort([](const NGfx::SVideoMode& a,const NGfx::SVideoMode& b) {
		return a.nXSize<b.nXSize || (a.nXSize==b.nXSize && a.nYSize<b.nYSize);
	});
	// Keep the current window dimensions selectable, even when not a monitor mode.
	for(auto i=modes.begin(); i!=modes.end();)
		if(i->nXSize<800 || i->nYSize<600) i=modes.erase(i); else ++i;
	for(auto i=modes.begin(); i!=modes.end(); ++i)
	{
		auto next=i; ++next;
		int artwork=i==modes.begin()?171:(next==modes.end()?173:172);
		WCHAR text[64];
		swprintf(text,64,L"<right>%d x %d",i->nXSize,i->nYSize);
		pResolution->AddItem(EncodeVideoModeID(i->nXSize,i->nYSize),CComplexComboBox::SInfo(text),artwork);
	}
	pResolution->SetSelectedItem(GetCurrentResolution());
	displayRevision=S2Platform::Display().revision;
	bIgnoreNotify=previous;
}
bool CVideoOptionsUI::Update(const STime& time, NGScene::I2DGameView* view)
{
	if(IsValid(pResolution) && displayRevision!=S2Platform::Display().revision) RefreshModes();
	UpdateFromConfig(); // Also tracks hotkeys and a display-mode rollback.
	CEmptyOptionsUI::Update(time,view);
	return true;
}
void CVideoOptionsUI::UpdateFromConfig()
{
	const bool previous=bIgnoreNotify;
	bIgnoreNotify=true;
	auto select=[this](CComplexComboBox* combo,int value) {
		if(IsValid(combo) && (!configInitialized || combo->GetSelectedItem()!=value)) combo->SetSelectedItem(value);
	};
#if !defined(__ANDROID__)
	select(pResolution,GetCurrentResolution());
	select(pFullscreen,NGlobal::GetVar("gfx_fullscreen",0).GetInt());
	select(pExtraVideo,NGlobal::GetVar(extraVideoVar,1).GetInt()!=0);
#else
	const int scale=NGlobal::GetVar("android_render_scale",100).GetInt();
	select(pRenderScale,scale==75 || scale==50 ? scale : 100);
	select(pGraphics,Clamp(NGlobal::GetVar("android_graphics",0).GetInt(),0,3));
#endif
	select(pAnisotropicLevel,NGlobal::GetVar("gfx_anisotropic_filter",1).GetInt()>1?16:1);
	select(pVSync,NGlobal::GetVar("gfx_vsync",1).GetInt()!=0);
	select(pAntialiasing,NGlobal::GetVar(antialiasingVar,0).GetInt()==1?1:0);
	select(pShowFPS,NGlobal::GetVar("gfx_show_fps",0).GetInt()!=0);
	configInitialized=true;
	bIgnoreNotify=previous;
}
void CVideoOptionsUI::ArrangeControls()
{
	// Obsolete fields were excluded from the template. Do not disable sibling
	// windows here: combo drop-down lists also belong directly to this panel.
	const struct { CComplexComboBox* combo; const wchar_t* label; } rows[]={
#if !defined(__ANDROID__)
		{pResolution,VideoText(L"RESOLUTION",L"\u0420\u0410\u0417\u0420\u0415\u0428\u0415\u041d\u0418\u0415")},
		{pFullscreen,VideoText(L"WINDOW MODE",L"\u0420\u0415\u0416\u0418\u041c \u041e\u041a\u041d\u0410")},
		{pExtraVideo,VideoText(L"HD TEXTURES",L"HD \u0422\u0415\u041a\u0421\u0422\u0423\u0420\u042b")},
#else
		{pRenderScale,VideoText(L"RENDER SCALE",L"\u0420\u0415\u041d\u0414\u0415\u0420\u0418\u041d\u0413")},
		{pGraphics,VideoText(L"GRAPHICS",L"\u0413\u0420\u0410\u0424\u0418\u041a\u0410")},
#endif
		{pAnisotropicLevel,VideoText(L"ANISOTROPY",L"\u0410\u041d\u0418\u0417\u041e\u0422\u0420\u041e\u041f\u0418\u042f")},
		{pVSync,L"V-SYNC"},
		{pAntialiasing,VideoText(L"ANTIALIASING",L"\u0421\u0413\u041b\u0410\u0416\u0418\u0412\u0410\u041d\u0418\u0415")},
		{pShowFPS,VideoText(L"SHOW FPS",L"\u041f\u041e\u041a\u0410\u0417\u0410\u0422\u042c FPS")}
	};
	const int labelX=pDefault->GetAuthoredPosition().x;
	const int fieldWidth=153;
	const auto* first=rows[0].combo;
	const int valueX=first->GetAuthoredPosition().x+first->GetAuthoredSize().x-fieldWidth;
	int y=148; // Start beside the first tab, just below the book heading.
	int row=0;
	for(const auto& field:rows)
	{
		auto* combo=field.combo;
		const int reduction=combo->GetAuthoredSize().x-fieldWidth;
		list<CPtr<CWindow>> parts;
		combo->GetChildrenList(&parts);
		for(auto part:parts)
		{
			part->SetToolTip(0);
			const SPoint size=part->GetSize();
			if(size.x>=fieldWidth) part->SetSize(SPoint(size.x-reduction,size.y));
		}
		combo->SetSize(SPoint(fieldWidth,combo->GetSize().y));
		combo->SetToolTip(0); // The reused fields describe obsolete quality options.
		combo->SetPosition(combo->AuthoredToLayout(SPoint(valueX,y)));
		char id[40]; sprintf(id,"graphics_label_%d",row++);
		CText* label=new CText(SWindowInfo(this,SPoint(labelX,y-7),SPoint(valueX-labelX-10,42),id,
			STYLE_VISIBLE|STYLE_ENABLED|STYLE_TRANSPARENT));
		label->EnableAdaptiveLayout();
		label->SetText(GetDBString(4404)+field.label);
		y+=42;
	}
	const SPoint reset=pDefault->GetAuthoredPosition();
	pDefault->SetPosition(pDefault->AuthoredToLayout(SPoint(reset.x,y+16)));
}
bool CVideoOptionsUI::ProcessMessage(const SEvent& event)
{
	switch(event.nEvent)
	{
	case EVENT_NOTIFY:
		{
			if(bIgnoreNotify) return true;
			bIgnoreNotify=true;
#if defined(__ANDROID__)
			const int oldAA=NGlobal::GetVar(antialiasingVar,0).GetInt();
			const int oldScale=NGlobal::GetVar("android_render_scale",100).GetInt();
			const int oldGraphics=NGlobal::GetVar("android_graphics",0).GetInt();
#endif
			if(event.szID=="default")
			{
				NGlobal::ResetVar("gfx_anisotropic_filter");
				NGlobal::ResetVar("gfx_vsync");
				NGlobal::ResetVar(antialiasingVar);
				NGlobal::ResetVar("gfx_show_fps");
#if !defined(__ANDROID__)
				NGlobal::ResetVar(extraVideoVar);
#else
				NGlobal::ResetVar("android_render_scale");
				NGlobal::ResetVar("android_graphics");
#endif
			}
#if !defined(__ANDROID__)
			else if((IsValid(pResolution) && event.szID==pResolution->GetWindowID()) ||
				(IsValid(pFullscreen) && event.szID==pFullscreen->GetWindowID()))
			{
				if(pResolution->GetSelectedItem()==GetCurrentResolution() &&
					pFullscreen->GetSelectedItem()==NGlobal::GetVar("gfx_fullscreen",0).GetInt())
				{ bIgnoreNotify=false; return true; }
				NGScene::BeginDisplayChange();
				SetCurrentResolution(pResolution->GetSelectedItem());
				NGlobal::SetVar("gfx_fullscreen",pFullscreen->GetSelectedItem());
				if(event.szID==pFullscreen->GetWindowID() && pFullscreen->GetSelectedItem()==1)
				{
					// Arbitrary window dimensions are not necessarily monitor modes.
					int width,height; NGScene::GetConfiguredVideoMode(&width,&height);
					list<NGfx::SVideoMode> modes; NGfx::GetModesList(&modes);
					bool supported=false;
					for(const auto& mode:modes) if(mode.fullScreen==NGfx::FULL_SCREEN && mode.nXSize==width && mode.nYSize==height) supported=true;
					NGfx::SVideoMode desktop;
					if(!supported && NGfx::GetDesktopVideoMode(&desktop)) SetCurrentResolution(EncodeVideoModeID(desktop.nXSize,desktop.nYSize));
				}
				if(!NGScene::SetModeFromConfig(false)) NGScene::RevertDisplayChange();
			}
#endif
			else if(IsValid(pAnisotropicLevel) && event.szID==pAnisotropicLevel->GetWindowID())
				NGlobal::SetVar("gfx_anisotropic_filter",pAnisotropicLevel->GetSelectedItem());
			else if(IsValid(pVSync) && event.szID==pVSync->GetWindowID())
				NGlobal::SetVar("gfx_vsync",pVSync->GetSelectedItem());
			else if(IsValid(pAntialiasing) && event.szID==pAntialiasing->GetWindowID())
				NGlobal::SetVar(antialiasingVar,pAntialiasing->GetSelectedItem());
			else if(IsValid(pShowFPS) && event.szID==pShowFPS->GetWindowID())
				NGlobal::SetVar("gfx_show_fps",pShowFPS->GetSelectedItem());
#if !defined(__ANDROID__)
			else if(IsValid(pExtraVideo) && event.szID==pExtraVideo->GetWindowID())
				NGlobal::SetVar(extraVideoVar,pExtraVideo->GetSelectedItem());
#else
			else if(IsValid(pRenderScale) && event.szID==pRenderScale->GetWindowID())
				NGlobal::SetVar("android_render_scale",pRenderScale->GetSelectedItem());
			else if(IsValid(pGraphics) && event.szID==pGraphics->GetWindowID())
				NGlobal::SetVar("android_graphics",pGraphics->GetSelectedItem());
			// Shadows change the render targets, so the graphics level needs a mode reset too.
			if((oldAA!=NGlobal::GetVar(antialiasingVar,0).GetInt() ||
				oldScale!=NGlobal::GetVar("android_render_scale",100).GetInt() ||
				oldGraphics!=NGlobal::GetVar("android_graphics",0).GetInt()) && !NGScene::SetModeFromConfig(false))
			{
				NGlobal::SetVar(antialiasingVar,oldAA);
				NGlobal::SetVar("android_render_scale",oldScale);
				NGlobal::SetVar("android_graphics",oldGraphics);
				NGScene::SetModeFromConfig(true);
			}
#endif
			bIgnoreNotify=false;
			UpdateFromConfig();
			break;
		}
	case EVENT_TEMPLATELOAD:
		{
			pDefault=new CHoverButton(event.pLoader->GetControl("default"));
			pDefault->AddTextState(CHoverButton::STATE_NORMAL,GetDBString(4404)+GetDBString(4377));
			pDefault->AddTextState(CHoverButton::STATE_HOVER,GetDBString(4405)+GetDBString(4377));
#if !defined(__ANDROID__)
			pResolution=new CComplexComboBox(event.pLoader->GetControl("resolution"));
			RefreshModes();
			pFullscreen=new CComplexComboBox(event.pLoader->GetControl("quality"));
			pFullscreen->AddItem(0,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Window",L"\u041e\u043a\u043d\u043e")),171);
			pFullscreen->AddItem(1,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Fullscreen",L"\u041f\u043e\u043b\u043d\u044b\u0439 \u044d\u043a\u0440\u0430\u043d")),172);
			pFullscreen->AddItem(2,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Borderless",L"\u0411\u0435\u0437 \u0440\u0430\u043c\u043a\u0438")),173);
#else
			pRenderScale=new CComplexComboBox(event.pLoader->GetControl("resolution"));
			pRenderScale->AddItem(100,CComplexComboBox::SInfo(L"<right>100%"),171);
			pRenderScale->AddItem(75,CComplexComboBox::SInfo(L"<right>75%"),172);
			pRenderScale->AddItem(50,CComplexComboBox::SInfo(L"<right>50%"),173);
			pGraphics=new CComplexComboBox(event.pLoader->GetControl("quality"));
			pGraphics->AddItem(0,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Very low",L"\u041e\u0447\u0435\u043d\u044c \u043d\u0438\u0437\u043a\u0430\u044f")),171);
			pGraphics->AddItem(1,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Low",L"\u041d\u0438\u0437\u043a\u0430\u044f")),172);
			pGraphics->AddItem(2,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Medium",L"\u0421\u0440\u0435\u0434\u043d\u044f\u044f")),172);
			pGraphics->AddItem(3,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"High",L"\u0412\u044b\u0441\u043e\u043a\u0430\u044f")),173);
#endif
			pAnisotropicLevel=new CComplexComboBox(event.pLoader->GetControl("anisotropic_level"));
			pAnisotropicLevel->AddItem(1,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Off",L"\u0412\u044b\u043a\u043b.")),171);
			pAnisotropicLevel->AddItem(16,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Maximum",L"\u041c\u0430\u043a\u0441\u0438\u043c\u0443\u043c")),173);
			pVSync=new CComplexComboBox(event.pLoader->GetControl("texture_quality"));
			AddToggleItems(pVSync);
			pAntialiasing=new CComplexComboBox(event.pLoader->GetControl("smoothness"));
			pAntialiasing->AddItem(0,CComplexComboBox::SInfo(wstring(L"<right>")+VideoText(L"Off",L"\u0412\u044b\u043a\u043b.")),171);
#if defined(__ANDROID__)
			pAntialiasing->AddItem(1,CComplexComboBox::SInfo(L"<right>MSAA 4x"),173);
#else
			pAntialiasing->AddItem(1,CComplexComboBox::SInfo(L"<right>FXAA"),173);
#endif
			pShowFPS=new CComplexComboBox(event.pLoader->GetControl("fsaa_level"));
			AddToggleItems(pShowFPS);
#if !defined(__ANDROID__)
			pExtraVideo=new CComplexComboBox(event.pLoader->GetControl(extraVideoControl));
			AddToggleItems(pExtraVideo);
#endif
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		ArrangeControls();
		UpdateFromConfig();
		break;
	}
	return CEmptyOptionsUI::ProcessMessage(event);
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CAudioOptionsUI
bool SelectGraphicsOptionForDiagnostics(const string& name, int value, int height)
{
	CInterface* ui=CurrentInterfaceForDiagnostics();
	if(!IsValid(ui)) return false;
	CWindow* options=ui->GetChildByID("options");
	if(!IsValid(options) || !dynamic_cast<CVideoOptionsUI*>(options)) return false;
	if(name=="dropdown")
	{
		const char* fields[]={
#if defined(__ANDROID__)
			"resolution","quality","anisotropic_level","texture_quality","smoothness","fsaa_level",nullptr
#else
			"resolution","quality","anisotropic_level","texture_quality","smoothness","fsaa_level",extraVideoControl
#endif
		};
		if(value<0 || value>=7 || !fields[value]) return false;
		CComboBox* combo=dynamic_cast<CComboBox*>(options->GetChildByID(fields[value]));
		return IsValid(combo) && combo->ProcessMessage(SEvent(EVENT_NOTIFY,height?"list":"drop_list"));
	}
	const char* control=0;
#if defined(__ANDROID__)
	if(name=="scale" && (value==100 || value==75 || value==50)) control="resolution";
	else if(name=="graphics" && value>=0 && value<=3) control="quality";
#else
	if(name=="resolution") {control="resolution"; value=EncodeVideoModeID(value,height);}
	else if(name=="fullscreen") control="quality";
#endif
	else if(name=="anisotropy") control="anisotropic_level";
	else if(name=="vsync") control="texture_quality";
	else if(name=="antialiasing") control="smoothness";
	else if(name=="fps") control="fsaa_level";
#if !defined(__ANDROID__)
	else if(name=="hd") control=extraVideoControl;
#endif
	if(!control) return false;
	CComplexComboBox* combo=dynamic_cast<CComplexComboBox*>(options->GetChildByID(control));
	if(!IsValid(combo)) return false;
	combo->SetSelectedItem(value);
	return combo->GetSelectedItem()==value;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
class CAudioOptionsUI: public CEmptyOptionsUI
{
	OBJECT_NOCOPY_METHODS(CAudioOptionsUI)
private:
	ZDATA_(CEmptyOptionsUI)
	CObj<CHoverButton> pApply;
	CObj<CHoverButton> pDefault;
	CObj<CComplexScroll> pSoundVolume;
	CObj<CComplexScroll> pMusicVolume;
	CObj<CComplexComboBox> pOutputType;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CEmptyOptionsUI*)this); f.Add(2,&pApply); f.Add(3,&pDefault); f.Add(4,&pSoundVolume); f.Add(5,&pMusicVolume); f.Add(6,&pOutputType); return 0; }

	void UpdateFromConfig();

public:
	CAudioOptionsUI() {}
	CAudioOptionsUI( const SWindowInfo &sInfo );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CAudioOptionsUI::CAudioOptionsUI( const SWindowInfo &sInfo ):
	CEmptyOptionsUI( sInfo, NGame::OS_AUDIO )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void CAudioOptionsUI::UpdateFromConfig()
{
	UpdateUIElement( GetUIWindow<CCheckButton>( this, "char_responses" ), "ui_charresponses" );
	UpdateUIElement( GetUIWindow<CCheckButton>( this, "char_subtitles" ), "ui_charresponsessubtitles" );
	pSoundVolume->SetValue( NGlobal::GetVar( "sound_sfxvolume", 0 ).GetFloat() );
	pMusicVolume->SetValue( NGlobal::GetVar( "sound_musicvolume", 0 ).GetFloat() );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CAudioOptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_NOTIFY:
		{
			if (sEvent.szID == "char_responses" || sEvent.szID == "char_subtitles")
			{
				// Look up the existing child tree, including pages restored from older saves.
				UpdateConfig( GetUIWindow<CCheckButton>( this, sEvent.szID ),
					sEvent.szID == "char_responses" ? "ui_charresponses" : "ui_charresponsessubtitles" );
				NGlobal::SaveConfig(".\\cfg\\config.cfg");
			}
			else if (sEvent.szID == "apply" || sEvent.szID == "sound_volume" || sEvent.szID == "music_volume")
            {
                // The shipped audio page has no Apply button. Scroll notifications
                // must update the live mixer, including already playing channels.
                NGlobal::SetVar("sound_sfxvolume", pSoundVolume->GetValue());
                NGlobal::SetVar("sound_musicvolume", pMusicVolume->GetValue());
                NGlobal::SaveConfig(".\\cfg\\config.cfg");
            }
			else if ( sEvent.szID == "default" )
			{
				NGlobal::ResetVar( "sound_sfxvolume" );
				NGlobal::ResetVar( "sound_musicvolume" );
				NGlobal::ResetVar( "ui_charresponses" );
				NGlobal::ResetVar( "ui_charresponsessubtitles" );
				UpdateFromConfig();
                NGlobal::SaveConfig(".\\cfg\\config.cfg");
			}

			break;
		}
	case EVENT_TEMPLATELOAD:
		{
			pApply = new CHoverButton( sEvent.pLoader->GetControl( "apply" ) );
			pDefault = new CHoverButton( sEvent.pLoader->GetControl( "default" ) );
			pSoundVolume = new CComplexScroll( sEvent.pLoader->GetControl( "sound_volume" ) );
			pMusicVolume = new CComplexScroll( sEvent.pLoader->GetControl( "music_volume" ) );

			pApply->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4376 ) );
			pApply->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4376 ) );
			pDefault->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4377 ) );
			pDefault->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4377 ) );

			pOutputType = new CComplexComboBox( sEvent.pLoader->GetControl( "outputtype" ) );
			pOutputType->SetStateInfo( CComplexComboBox::STATE_NORMAL, CComplexComboBox::SInfo( NUI::GetDBString( 4402 ) ) );
			pOutputType->SetStateInfo( CComplexComboBox::STATE_HILIGHTED, CComplexComboBox::SInfo( NUI::GetDBString( 4401 ) ) );
			pOutputType->SetStateInfo( CComplexComboBox::STATE_SELECTED, CComplexComboBox::SInfo( NUI::GetDBString( 4402 ) ) );
			pOutputType->SetStateInfo( CComplexComboBox::STATE_DISABLED, CComplexComboBox::SInfo( NUI::GetDBString( 4402 ) ) );
			pOutputType->AddItem( 0, CComplexComboBox::SInfo( NUI::GetDBString( 4420 ) ), 171 );
			pOutputType->AddItem( 1, CComplexComboBox::SInfo( NUI::GetDBString( 4421 ) ), 172 );
			pOutputType->AddItem( 3, CComplexComboBox::SInfo( NUI::GetDBString( 4422 ) ), 172 );
			pOutputType->AddItem( 4, CComplexComboBox::SInfo( NUI::GetDBString( 4423 ) ), 172 );
			pOutputType->AddItem( 5, CComplexComboBox::SInfo( NUI::GetDBString( 4424 ) ), 172 );
			pOutputType->AddItem( 6, CComplexComboBox::SInfo( NUI::GetDBString( 4425 ) ), 173 );
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			UpdateFromConfig();
			break;
		}
	}

	return CEmptyOptionsUI::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CGamePlayOptionsUI
////////////////////////////////////////////////////////////////////////////////////////////////////
static NDb::CUIContainer* MakeGameplayOptionsTemplate()
{
	auto* original=NDb::GetUIContainer(163);
	auto* modern=new NDb::CUIContainer;modern->nWidth=original->nWidth;modern->nHeight=original->nHeight;
	for(auto control:original->controls) {
		if(control->szID!="default") {modern->controls.push_back(control);continue;}
		for(int part=0;part<2;++part) {
			auto* button=new NDb::CUIControl;
			button->type=control->type;button->szID=part?"convenience_options":"default";
			button->nColor=control->nColor;button->nDepth=control->nDepth;
			button->bVisible=control->bVisible;button->bDefault=false;
			button->bTopmost=control->bTopmost;button->bBottommost=control->bBottommost;button->bTransparent=control->bTransparent;
			button->rect=control->rect;const int middle=(control->rect.x1+control->rect.x2)/2;
			if(part)button->rect.x1=middle;else button->rect.x2=middle;
			for(int n=0;n<NDb::N_CTRL_SOUNDS;++n)button->pSounds[n]=control->pSounds[n];
			for(int n=0;n<NDb::N_CTRL_TEXTURES;++n)button->pTextures[n]=control->pTextures[n];
			for(int n=0;n<NDb::N_CTRL_MODELS;++n)button->pModels[n]=control->pModels[n];
			button->pString=control->pString;button->pContainer=control->pContainer;button->pNestedUIContainer=control->pNestedUIContainer;
			button->toolTipAnchorType=NDb::UIA_NONE;button->sToolTipAnchor=control->sToolTipAnchor;
			modern->controls.push_back(button);
		}
	}
	return modern;
}
class CGamePlayOptionsUI: public CEmptyOptionsUI
{
	OBJECT_NOCOPY_METHODS(CGamePlayOptionsUI)
private:
	ZDATA_(CEmptyOptionsUI)
	CObj<CHoverButton> pDefault;
	CObj<CComplexScroll> pTooltipDelay;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CEmptyOptionsUI*)this); f.Add(2,&pDefault); f.Add(3,&pTooltipDelay); return 0; }

	// Non-owning refs to the auto-instantiated checkbox controls + the blood-warning text (re-fetched
	// at EVENT_TEMPLATELOADCOMPLETE; transient -> not serialized).  The release DROPPED the dev pApply +
	// difficulty combo: the gameplay options now apply live on every change.
	CPtr<CText> pShowBloodText;
	CPtr<CCheckButton> pShowBlood;
	CPtr<CCheckButton> pShowIcons;
	CPtr<CCheckButton> pShowHints;
	CPtr<CCheckButton> pAutosaves;
	CPtr<CCheckButton> pShowPathInRT;
	CPtr<CCheckButton> pForceTurnBased;
	CPtr<CCheckButton> pDblClkMoveInRT;

	void UpdateFromConfig();    // @0x2211f0

public:
	CGamePlayOptionsUI() {}
	CGamePlayOptionsUI( const SWindowInfo &sInfo );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CGamePlayOptionsUI::CGamePlayOptionsUI( const SWindowInfo &sInfo ):
	CEmptyOptionsUI( sInfo, NGame::OS_GAMEPLAY )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CGamePlayOptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pDefault = new CHoverButton( sEvent.pLoader->GetControl( "default" ) );
			pDefault->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + L"<font size=18pt>" + GetDBString( 4377 ) );
			pDefault->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + L"<font size=18pt>" + GetDBString( 4377 ) );

			// Retail gameplay container (163) ships a tooltip-delay scroll the dev never built -> build
			// it as a CComplexScroll so its nested plus/minus/slider template binds.
			pTooltipDelay = new CComplexScroll( sEvent.pLoader->GetControl( "tooltip_delay" ) );
			auto* extra=new CHoverButton(sEvent.pLoader->GetControl("convenience_options"));
			extra->AddTextState(CHoverButton::STATE_NORMAL,GetDBString(4404)+L"<font size=18pt>"+VideoText(L"CONVENIENCE",L"\u0423\u0414\u041e\u0411\u0421\u0422\u0412\u0410"));
			extra->AddTextState(CHoverButton::STATE_HOVER,GetDBString(4405)+L"<font size=18pt>"+VideoText(L"CONVENIENCE",L"\u0423\u0414\u041e\u0411\u0421\u0422\u0412\u0410"));
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			// Grab the auto-instantiated checkbox controls + the blood-warning text, then sync the UI
			// to the current config.
			pShowBloodText = GetUIWindow<CText>( this, "show_blood_text" );
			pShowBlood = GetUIWindow<CCheckButton>( this, "show_blood" );
			pShowIcons = GetUIWindow<CCheckButton>( this, "show_icons" );
			pShowHints = GetUIWindow<CCheckButton>( this, "show_hints" );
			pAutosaves = GetUIWindow<CCheckButton>( this, "autosaves" );
			pShowPathInRT = GetUIWindow<CCheckButton>( this, "rt_showpath" );
			pForceTurnBased = GetUIWindow<CCheckButton>( this, "force_turnbased" );
			pDblClkMoveInRT = GetUIWindow<CCheckButton>( this, "rt_dblclk_move" );
			UpdateFromConfig();
			break;
		}
	case EVENT_NOTIFY:
		{
			if(sEvent.szID=="convenience_options") {GetInterface()->ShowConvenienceOptions();return true;}
			if ( sEvent.szID == "default" )
			{
				NGlobal::ResetVar( "ui_showicons" );
				NGlobal::ResetVar("ui_weapon_comparison");
				NGlobal::ResetVar("ui_keyboard_help");
				NGlobal::ResetVar("input_mac_numpad");
				NGlobal::ResetVar("game_other_turn_speed");
				NGlobal::ResetVar( "ui_showhints" );
				NGlobal::ResetVar( "cheat_blood" );
				NGlobal::ResetVar( "game_autosaves" );
				NGlobal::ResetVar( "game_pathinrealtime" );
				NGlobal::ResetVar( "game_forceturnbased" );
				NGlobal::ResetVar( "game_dblclkmoveinrealtime" );
				NGlobal::ResetVar( "ui_tooltipdelay" );
				UpdateFromConfig();
			}
			else
			{
				// Any other notification = a control changed -> write every var back live.
				UpdateConfig( pShowIcons, "ui_showicons" );
				UpdateConfig( pShowHints, "ui_showhints" );
				UpdateConfig( pShowBlood, "cheat_blood" );
				UpdateConfig( pAutosaves, "game_autosaves" );
				UpdateConfig( pShowPathInRT, "game_pathinrealtime" );
				UpdateConfig( pForceTurnBased, "game_forceturnbased" );
				UpdateConfig( pDblClkMoveInRT, "game_dblclkmoveinrealtime" );
				NGlobal::SetVar( "ui_tooltipdelay", NGlobal::CValue( pTooltipDelay->GetValue() ) );
			}
			NGlobal::SaveConfig(".\\cfg\\config.cfg");
			break;
		}
	}

	return CEmptyOptionsUI::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// UpdateFromConfig @0x2211f0 -- pull every gameplay config var into its control.  ui_germanversion
// (the censored-build flag) hides the blood option; the tooltip scroll holds the 0..1 ratio.
////////////////////////////////////////////////////////////////////////////////////////////////////
void CGamePlayOptionsUI::UpdateFromConfig()
{
	bool bShowBlood = ( NGlobal::GetVar( "ui_germanversion" ).GetFloat() == 0.0f );
	if ( IsValid( pShowBlood ) )
		pShowBlood->SetStyle( STYLE_VISIBLE, bShowBlood );
	if ( IsValid( pShowBloodText ) )
		pShowBloodText->SetStyle( STYLE_VISIBLE, bShowBlood );

	UpdateUIElement( pShowIcons, "ui_showicons" );
	UpdateUIElement( pShowHints, "ui_showhints" );
	UpdateUIElement( pShowBlood, "cheat_blood" );
	UpdateUIElement( pAutosaves, "game_autosaves" );
	UpdateUIElement( pShowPathInRT, "game_pathinrealtime" );
	UpdateUIElement( pForceTurnBased, "game_forceturnbased" );
	UpdateUIElement( pDblClkMoveInRT, "game_dblclkmoveinrealtime" );

	pTooltipDelay->SetValue( NGlobal::GetVar( "ui_tooltipdelay" ).GetFloat() );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CControlsOptionsUI
////////////////////////////////////////////////////////////////////////////////////////////////////
class CControlsOptionsUI: public CEmptyOptionsUI
{
	OBJECT_NOCOPY_METHODS(CControlsOptionsUI)
private:
	ZDATA_(CEmptyOptionsUI)
	CObj<CHoverButton> pDefault;
	CObj<CComplexScroll> pCameraSensivity;
	CObj<CComplexScroll> pScrollSensivity;
	CObj<CComplexScroll> pSelectionFrameSensivity;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CEmptyOptionsUI*)this); f.Add(2,&pDefault); f.Add(3,&pCameraSensivity); f.Add(4,&pScrollSensivity); f.Add(5,&pSelectionFrameSensivity); return 0; }

	// Non-owning refs to the auto-instantiated invert checkboxes (re-fetched at TEMPLATELOADCOMPLETE;
	// transient -> not serialized).  The release DROPPED the dev pApply + mouse-sensitivity scroll:
	// the controls options apply live, and the "reduce_lag" checkbox drives gfx_block_buffering.
	CPtr<CCheckButton> pInvTurnX;
	CPtr<CCheckButton> pInvTurnY;
	CPtr<CCheckButton> pInvScrollX;
	CPtr<CCheckButton> pInvScrollY;
	CPtr<CCheckButton> pReduceMouseLag;

	void UpdateFromConfig();    // @0x2214a0

public:
	CControlsOptionsUI() {}
	CControlsOptionsUI( const SWindowInfo &sInfo );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CControlsOptionsUI::CControlsOptionsUI( const SWindowInfo &sInfo ):
	CEmptyOptionsUI( sInfo, NGame::OS_CONTROLS )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// Sensitivity scrolls store a 0..100 int that maps to/from the config var via the release's affine
// curve: var = (int*2.7 + 30)/100  (range 0.30..3.0, default 1.0 <=> int 26).  The raw CScroll int
// API is used (not CComplexScroll's 0..1 ratio) so the stored var matches what the camera consumes.
////////////////////////////////////////////////////////////////////////////////////////////////////
static void WriteSensVar( CComplexScroll *pScroll, const string &szVar )
{
	if ( IsValid( pScroll ) )
		NGlobal::SetVar( szVar, NGlobal::CValue( ( ( (CScroll*)pScroll )->GetValue() * 2.7f + 30.0f ) * 0.01f ) );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
static void ReadSensVar( CComplexScroll *pScroll, const string &szVar )
{
	if ( IsValid( pScroll ) )
	{
		float fVal = NGlobal::GetVar( szVar, NGlobal::CValue( 1.0f ) ).GetFloat();
		( (CScroll*)pScroll )->SetValue( Float2Int( ( fVal * 100.0f - 30.0f ) / 2.7f ) );
		( (CScroll*)pScroll )->SetMaxValue( 100 );
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CControlsOptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pDefault = new CHoverButton( sEvent.pLoader->GetControl( "default" ) );
			// Retail container 164 ships scroll/camera/selframe sensitivity scrolls (the release dropped
			// the dev mouse-sensitivity scroll). Build each as a CComplexScroll so its nested plus/minus/
			// slider template binds (matches the retail nesting).
			pScrollSensivity = new CComplexScroll( sEvent.pLoader->GetControl( "scroll_sensivity" ) );
			pCameraSensivity = new CComplexScroll( sEvent.pLoader->GetControl( "camera_sensivity" ) );
			pSelectionFrameSensivity = new CComplexScroll( sEvent.pLoader->GetControl( "selframe_sensivity" ) );

			pDefault->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4377 ) );
			pDefault->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4377 ) );
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			pInvTurnX = GetUIWindow<CCheckButton>( this, "invert_turnx" );
			pInvTurnY = GetUIWindow<CCheckButton>( this, "invert_turny" );
			pInvScrollX = GetUIWindow<CCheckButton>( this, "invert_scrollx" );
			pInvScrollY = GetUIWindow<CCheckButton>( this, "invert_scrolly" );
			pReduceMouseLag = GetUIWindow<CCheckButton>( this, "reduce_lag" );
			UpdateFromConfig();
			break;
		}
	case EVENT_NOTIFY:
		{
			if ( sEvent.szID == "default" )
			{
				NGlobal::ResetVar( "game_invertturnx" );
				NGlobal::ResetVar( "game_invertturny" );
				NGlobal::ResetVar( "game_invertscrollx" );
				NGlobal::ResetVar( "game_invertscrolly" );
				NGlobal::ResetVar( "game_camerasensivity" );
				NGlobal::ResetVar( "game_scrollsensivity" );
				NGlobal::ResetVar( "game_selectionsensivity" );
				NGlobal::ResetVar( "gfx_block_buffering" );
				UpdateFromConfig();
				NGlobal::ProcessCommand( L"camera_update" );
			}
			else
			{
				UpdateConfig( pInvTurnX, "game_invertturnx" );
				UpdateConfig( pInvTurnY, "game_invertturny" );
				UpdateConfig( pInvScrollX, "game_invertscrollx" );
				UpdateConfig( pInvScrollY, "game_invertscrolly" );
				UpdateConfig( pReduceMouseLag, "gfx_block_buffering" );
				WriteSensVar( pCameraSensivity, "game_camerasensivity" );
				WriteSensVar( pScrollSensivity, "game_scrollsensivity" );
				WriteSensVar( pSelectionFrameSensivity, "game_selectionsensivity" );
				NGlobal::ProcessCommand( L"camera_update" );   // BUG 4: push new sensitivity/invert into the camera coeffs (the reset branch above already does)
			}
			break;
		}
	}

	return CEmptyOptionsUI::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// UpdateFromConfig @0x2214a0 -- pull the invert flags + the three sensitivity vars into the controls.
////////////////////////////////////////////////////////////////////////////////////////////////////
void CControlsOptionsUI::UpdateFromConfig()
{
	UpdateUIElement( pInvTurnX, "game_invertturnx" );
	UpdateUIElement( pInvTurnY, "game_invertturny" );
	UpdateUIElement( pInvScrollX, "game_invertscrollx" );
	UpdateUIElement( pInvScrollY, "game_invertscrolly" );
	UpdateUIElement( pReduceMouseLag, "gfx_block_buffering" );

	ReadSensVar( pCameraSensivity, "game_camerasensivity" );
	ReadSensVar( pScrollSensivity, "game_scrollsensivity" );
	ReadSensVar( pSelectionFrameSensivity, "game_selectionsensivity" );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CProfileDeleteDlg  --  release-new delete-confirm dialog (a top-level window loaded from its own
// container 420).  Shown by the profile screen; on OK it deletes the profile + notifies the parent.
// reg id 0xB36E2740.  operator& @0x22b980 (base, wsProfile, pNotify, pText, pOK, pCancel).
////////////////////////////////////////////////////////////////////////////////////////////////////
class CProfileDeleteDlg: public CWindow
{
	OBJECT_BASIC_METHODS(CProfileDeleteDlg)
private:
	ZDATA_(CWindow)
	wstring wsProfile;
	CPtr<CWindow> pNotify;
	CPtr<CText> pText;
	CObj<CHoverButton> pOK;
	CObj<CHoverButton> pCancel;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CWindow*)this); f.Add(2,&wsProfile); f.Add(3,&pNotify); f.Add(4,&pText); f.Add(5,&pOK); f.Add(6,&pCancel); return 0; }

public:
	CProfileDeleteDlg() {}
	CProfileDeleteDlg( const SWindowInfo &sInfo );

	void SetProfile( const wstring &wsName ) { wsProfile = wsName; }   // @0x229ca0
	void SetNotify( CWindow *pWindow ) { pNotify = pWindow; }          // pNotify member @+0x8c

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CProfileDeleteDlg::CProfileDeleteDlg( const SWindowInfo &sInfo ):
	CWindow( sInfo )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CProfileDeleteDlg::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pOK = new CHoverButton( sEvent.pLoader->GetControl( "ok" ) );
			pCancel = new CHoverButton( sEvent.pLoader->GetControl( "cancel" ) );

			pOK->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 11197 ) + GetDBString( 19055 ) );
			pOK->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 11198 ) + GetDBString( 19055 ) );
			pCancel->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 11197 ) + GetDBString( 19056 ) );
			pCancel->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 11198 ) + GetDBString( 19056 ) );
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			pText = GetUIWindow<CText>( this, "text" );
			if ( IsValid( pText ) )
				pText->SetText( GetDBString( 20989 ) + wsProfile );
			break;
		}
	case EVENT_NOTIFY:
		{
			if ( sEvent.szID == "ok" )
			{
				NMainLoop::DeleteProfile( S2FileIO::EncodeWindowsSaveName( wsProfile ) );
				SendMessage( pNotify, SEvent( EVENT_NOTIFY, GetWindowID() ) );
			}
			SetStyle( STYLE_VISIBLE, false );   // both OK and Cancel close the dialog
			break;
		}
	}

	return CWindow::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CProfileOptionsUI  --  release-new profile-management landing screen (OS_PROFILE, container 436).
// Lists the on-disk profiles, lets you create one (CEdit) / delete one (via CProfileDeleteDlg), and
// shows the active one selected.  reg id 0xB35051A0.  operator& @0x22bd70.
////////////////////////////////////////////////////////////////////////////////////////////////////
class CProfileOptionsUI: public CEmptyOptionsUI
{
	OBJECT_NOCOPY_METHODS(CProfileOptionsUI)
private:
	ZDATA_(CEmptyOptionsUI)
	CPtr<CEdit> pEdit;
	CObj<CHoverButton> pDefault;
	CObj<CHoverButton> pNewProfile;
	CObj<CHoverButton> pDeleteProfile;
	CObj<CComplexComboBox> pProfiles;
	CObj<CProfileDeleteDlg> pDeleteDlg;
	ZEND int operator&( CStructureSaver &f ) { f.Add(1,(CEmptyOptionsUI*)this); f.Add(2,&pEdit); f.Add(3,&pDefault); f.Add(4,&pNewProfile); f.Add(5,&pDeleteProfile); f.Add(6,&pProfiles); f.Add(7,&pDeleteDlg); return 0; }

	void UpdateFromConfig();        // @0x222580
	wstring GetSelectedProfile();

public:
	CProfileOptionsUI() {}
	CProfileOptionsUI( const SWindowInfo &sInfo );

	bool ProcessMessage( const SEvent &sEvent );
};
////////////////////////////////////////////////////////////////////////////////////////////////////
CProfileOptionsUI::CProfileOptionsUI( const SWindowInfo &sInfo ):
	CEmptyOptionsUI( sInfo, NGame::OS_PROFILE )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// The profile name (wstring) currently selected in the combo, or empty.
////////////////////////////////////////////////////////////////////////////////////////////////////
wstring CProfileOptionsUI::GetSelectedProfile()
{
	int nSel = pProfiles->GetSelectedItem();
	if ( nSel == -1 )
		return wstring();
	CComplexComboBox::SInfo sInfo;
	pProfiles->GetItem( nSel, &sInfo );
	return sInfo.wsText;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// UpdateFromConfig @0x222580 -- (re)fill the combo from the on-disk profiles + select the active one;
// disable "new profile" at the 20-profile cap.
////////////////////////////////////////////////////////////////////////////////////////////////////
void CProfileOptionsUI::UpdateFromConfig()
{
	NMainLoop::MakeDefaultProfile();

	list<string> profilesList;
	NMainLoop::GetProfilesList( &profilesList );
	string szActive = NMainLoop::GetActiveProfile();

	int nIndex = 0;
	for ( list<string>::iterator iProfile = profilesList.begin(); iProfile != profilesList.end(); iProfile++, nIndex++ )
	{
		int nTemplate = 172;
		if ( iProfile == profilesList.begin() )
			nTemplate = 171;
		list<string>::iterator iNext = iProfile; iNext++;
		if ( iNext == profilesList.end() )
			nTemplate = 173;

		wstring displayName;
		S2FileIO::DecodeWindowsSaveName( *iProfile, &displayName );
		pProfiles->AddItem( nIndex, CComplexComboBox::SInfo( displayName ), nTemplate );
		if ( *iProfile == szActive )
			pProfiles->SetSelectedItem( nIndex );
	}

	pNewProfile->SetStyle( STYLE_ENABLED, int( profilesList.size() ) < 20 );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// Find the first CEdit anywhere under pWindow (depth-first), regardless of its control name.
////////////////////////////////////////////////////////////////////////////////////////////////////
static CEdit* FindEditChild( CWindow *pWindow )
{
	list< CPtr<CWindow> > childrenList;
	pWindow->GetChildrenList( &childrenList );
	for ( list< CPtr<CWindow> >::iterator iChild = childrenList.begin(); iChild != childrenList.end(); iChild++ )
	{
		CEdit *pFound = dynamic_cast<CEdit*>( iChild->GetPtr() );
		if ( pFound != 0 )
			return pFound;
		pFound = FindEditChild( *iChild );
		if ( pFound != 0 )
			return pFound;
	}
	return 0;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool CProfileOptionsUI::ProcessMessage( const SEvent &sEvent )
{
	switch( sEvent.nEvent )
	{
	case EVENT_TEMPLATELOAD:
		{
			pDefault = new CHoverButton( sEvent.pLoader->GetControl( "default" ) );
			pDefault->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 4377 ) );
			pDefault->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 4377 ) );

			pNewProfile = new CHoverButton( sEvent.pLoader->GetControl( "newprofile" ) );
			pNewProfile->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 19819 ) );
			pNewProfile->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 19819 ) );
			pNewProfile->AddTextState( CHoverButton::STATE_DISABLED, GetDBString( 4402 ) + GetDBString( 19819 ) );

			pDeleteProfile = new CHoverButton( sEvent.pLoader->GetControl( "deleteprofile" ) );
			pDeleteProfile->AddTextState( CHoverButton::STATE_NORMAL, GetDBString( 4404 ) + GetDBString( 19818 ) );
			pDeleteProfile->AddTextState( CHoverButton::STATE_HOVER, GetDBString( 4405 ) + GetDBString( 19818 ) );

			pProfiles = new CComplexComboBox( sEvent.pLoader->GetControl( "currentprofile" ) );
			pProfiles->SetStateInfo( CComplexComboBox::STATE_NORMAL, CComplexComboBox::SInfo( GetDBString( 4402 ) ) );
			pProfiles->SetStateInfo( CComplexComboBox::STATE_HILIGHTED, CComplexComboBox::SInfo( GetDBString( 4401 ) ) );
			pProfiles->SetStateInfo( CComplexComboBox::STATE_SELECTED, CComplexComboBox::SInfo( GetDBString( 4402 ) ) );
			pProfiles->SetStateInfo( CComplexComboBox::STATE_DISABLED, CComplexComboBox::SInfo( GetDBString( 4402 ) ) );

			// The delete-confirm dialog is its own top-level window (container 420), notified back to us.
			pDeleteDlg = new CProfileDeleteDlg( SWindowInfo( GetInterface(), SPoint( 0, 0 ), SPoint( 1024, 768 ), "deletedlg", STYLE_ENABLED | STYLE_TOPMOST ) );
			LoadTemplate( pDeleteDlg, NDb::GetUIContainer( 420 ) );
			pDeleteDlg->SetNotify( this );
			break;
		}
	case EVENT_TEMPLATELOADCOMPLETE:
		{
			// Our 32MB game.db's container 436 names the edit control differently from the retail
			// "profilename" (GetUIWindow-by-name would log "control not found" + spawn a 0x0 phantom),
			// so bind it BY TYPE: the first CEdit anywhere under this screen.  Format DBString 19906 is
			// the release's edit font (4404 is the oversized menu-button tag).
			pEdit = FindEditChild( this );
			if ( IsValid( pEdit ) )
			{
				pEdit->SetMode( CEdit::FILENAME );
				pEdit->SetEditSize( 23 );
				pEdit->SetTextFormat( GetDBString( 19906 ) );
			}
			else
				csSystem << "OPTIONS: profile name CEdit not found in container 436 -> create disabled" << endl;

			// Fill the combo + select the active profile here, AFTER the combo's nested selected-view is
			// built -- doing it in EVENT_TEMPLATELOAD left the closed view blank on first open.
			UpdateFromConfig();
			break;
		}
	case EVENT_NOTIFY:
		{
			if ( sEvent.szID == "default" )
			{
				NGlobal::ResetVar( "game_profile" );
				NMainLoop::MakeDefaultProfile();
				pProfiles->RemoveAllItems();
				UpdateFromConfig();
			}
			else if ( sEvent.szID == "newprofile" )
			{
				list<string> profilesList;
				NMainLoop::GetProfilesList( &profilesList );
				if ( int( profilesList.size() ) < 20 && IsValid( pEdit ) &&
					S2FileIO::IsSafeSaveComponent( pEdit->GetText() ) )
				{
					string szNew = S2FileIO::EncodeWindowsSaveName( pEdit->GetText() );
					NMainLoop::CreateProfile( szNew );
					NMainLoop::SetActiveProfile( szNew );
					pEdit->SetText( L"" );
					pProfiles->RemoveAllItems();
					UpdateFromConfig();
				}
			}
			else if ( sEvent.szID == "deleteprofile" )
			{
				wstring wsSel = GetSelectedProfile();
				if ( !wsSel.empty() )
				{
					pDeleteDlg->SetProfile( wsSel );
					pDeleteDlg->SetStyle( STYLE_VISIBLE, true );
				}
			}
			else if ( sEvent.szID == "currentprofile" )
			{
				// Selecting a profile in the combo makes it the active one.
				wstring wsSel = GetSelectedProfile();
				if ( !wsSel.empty() )
					NMainLoop::SetActiveProfile( S2FileIO::EncodeWindowsSaveName( wsSel ) );
			}
			else if ( sEvent.szID == "deletedlg" )
			{
				// The delete dialog confirmed (it already removed the profile dir) -> refresh the list.
				pProfiles->RemoveAllItems();
				UpdateFromConfig();
			}
			break;
		}
	}

	return CEmptyOptionsUI::ProcessMessage( sEvent );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
} // NAMESPACE
////////////////////////////////////////////////////////////////////////////////////////////////////
namespace NGame
{
////////////////////////////////////////////////////////////////////////////////////////////////////
// COptionsInterface
////////////////////////////////////////////////////////////////////////////////////////////////////
class COptionsInterface: public NMainLoop::IInterfaceBase
{
	OBJECT_BASIC_METHODS(COptionsInterface);
private:
	NInput::CBind bindClose;
	NInput::CBind bindVideoOptions, bindAudioOptions, bindProfileOptions, bindGamePlayOptions, bindControlsOptions;

	ZDATA
	CObj<NUI::ICursor> pCursor;
	CObj<NUI::CInterface> pInterface;
	CObj<NUI::CScreenShot> pScreenShot;
	////
	CObj<NUI::CWindow> pOptionsUI;
	ZEND int operator&( CStructureSaver &f ) { f.Add(2,&pMission); f.Add(3,&pCursor); f.Add(4,&pInterface); f.Add(5,&pScreenShot); f.Add(6,&pOptionsUI); return 0; }
	CPtr<IMission> pMission;

public:
	COptionsInterface();
	bool RenderWhenInactive() const override { return true; }

	void Initialize( EOptionsScreen eScreen, NGScene::CScreenshotTexture *pScreenShotTexture, IMission *pMission );

	void Step();
	void OnGetFocus();
	bool ProcessEvent( const NInput::SEvent &eEvent );
	void RenderFrame();
};
////////////////////////////////////////////////////////////////////////////////////////////////////
COptionsInterface::COptionsInterface():
	bindClose( "cancel" ), bindVideoOptions( "video" ), bindAudioOptions( "audio" ), bindProfileOptions( "profiles" ), bindGamePlayOptions( "gameplay" ), bindControlsOptions( "controls" )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void COptionsInterface::Initialize( EOptionsScreen eScreen, NGScene::CScreenshotTexture *pScreenShotTexture, IMission *_pMission )
{
	pMission = _pMission;
	pCursor = NUI::ICursor::Create();
	pInterface = new NUI::CInterface( pCursor, 0, IsValid(pMission) ? pMission->GetSoundScene() : 0 );

	pScreenShot = new NUI::CScreenShot( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "clues", NUI::STYLE_ENABLED | NUI::STYLE_VISIBLE | NUI::STYLE_BOTTOMMOST ) );
	// Apply the menu treatment before adopting an existing screenshot as well.
	pScreenShot->SetMode( NUI::CScreenShot::BLACKANDWHITE, CVec4( 0.677f, 0.877f, 1.0f, 1.0f ) );
	if ( !IsValid( pScreenShotTexture ) )
	{
		pScreenShot->Generate();
	}
	else
		pScreenShot->SetTexture( pScreenShotTexture );

	switch( eScreen )
	{
	case OS_PROFILE:
		pOptionsUI = new NUI::CProfileOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		NUI::LoadTemplate( pOptionsUI, NDb::GetUIContainer( 436 ) );
		break;
	case OS_VIDEO:
	{
		pOptionsUI = new NUI::CVideoOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		CObj<NDb::CUIContainer> modern=NUI::MakeVideoOptionsTemplate();
		NUI::LoadTemplate( pOptionsUI, modern );
		break;
	}
	case OS_AUDIO:
		pOptionsUI = new NUI::CAudioOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		NUI::LoadTemplate( pOptionsUI, NDb::GetUIContainer( 162 ) );
		break;
	case OS_GAMEPLAY:
	{
		pOptionsUI = new NUI::CGamePlayOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		CObj<NDb::CUIContainer> modern=NUI::MakeGameplayOptionsTemplate();
		NUI::LoadTemplate( pOptionsUI, modern );
		break;
	}
	case OS_CONTROLS:
		pOptionsUI = new NUI::CControlsOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		NUI::LoadTemplate( pOptionsUI, NDb::GetUIContainer( 164 ) );
		break;
	default:
		pOptionsUI = new NUI::CEmptyOptionsUI( NUI::SWindowInfo( pInterface, NUI::SPoint( 0, 0 ), NUI::SPoint( 1024, 768 ), "options", NUI::STYLE_ENABLED ) );
		NUI::LoadTemplate( pOptionsUI, NDb::GetUIContainer( 170 ) );
		break;
	}

	pOptionsUI->ShowWindow( NUI::SWTYPE_SHOW );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void COptionsInterface::Step()
{
	MarkNewDGFrame();
	if ( CanRender() )
	{
		pInterface->UpdateCursor();
		pInterface->Step( GetTime() );
		RenderFrame();
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void COptionsInterface::OnGetFocus()
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
bool COptionsInterface::ProcessEvent( const NInput::SEvent &sEvent )
{
	NInput::SetSection( "menu" );

	pCursor->ProcessEvent( sEvent );

	if ( pInterface->ProcessEvent( sEvent ) )
		return true;

	if ( bindClose.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		return true;
	}
	else if ( bindVideoOptions.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		NMainLoop::Command( new NGame::CICOptions( NGame::OS_VIDEO, pScreenShot->GetTexture(), pMission ) );
	}
	else if ( bindAudioOptions.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		NMainLoop::Command( new NGame::CICOptions( NGame::OS_AUDIO, pScreenShot->GetTexture(), pMission ) );
	}
	else if ( bindProfileOptions.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		NMainLoop::Command( new NGame::CICOptions( NGame::OS_PROFILE, pScreenShot->GetTexture(), pMission ) );
	}
	else if ( bindGamePlayOptions.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		NMainLoop::Command( new NGame::CICOptions( NGame::OS_GAMEPLAY, pScreenShot->GetTexture(), pMission ) );
	}
	else if ( bindControlsOptions.ProcessEvent( sEvent ) )
	{
		NMainLoop::Command( new NMainLoop::CICExitModal() );
		NMainLoop::Command( new NGame::CICOptions( NGame::OS_CONTROLS, pScreenShot->GetTexture(), pMission ) );
	}

	return false;
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void COptionsInterface::RenderFrame()
{
	NGScene::ClearScreen( CVec3(0.5f, 0.5f, 0.5f ) );

	pInterface->Draw( GetTime() );

	NGScene::Flip();
}
////////////////////////////////////////////////////////////////////////////////////////////////////
// CICMission
////////////////////////////////////////////////////////////////////////////////////////////////////
CICOptions::CICOptions( EOptionsScreen _eScreen, NGScene::CScreenshotTexture *_pScreenShotTexture, IMission *_pMission ):
	eScreen( _eScreen ), pMission( _pMission ), pScreenShotTexture( _pScreenShotTexture )
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void CICOptions::Exec()
{
	COptionsInterface *pRes = new COptionsInterface();
	pRes->Initialize( eScreen, pScreenShotTexture, pMission );
	PushInterface( pRes );
}
////////////////////////////////////////////////////////////////////////////////////////////////////
} // namespace
////////////////////////////////////////////////////////////////////////////////////////////////////
using namespace NUI;
REGISTER_SAVELOAD_CLASS( 0xB0815150, COptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB0815151, CVideoOptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB0815152, CAudioOptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB0815153, CGamePlayOptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB0815154, CControlsOptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB0815155, CComplexSlider );
REGISTER_SAVELOAD_CLASS( 0xB0815156, CComplexScroll );	// was dev CComplexTextSlider (dropped; merged into CComplexSlider) -- release reused this id for CComplexScroll
REGISTER_SAVELOAD_CLASS( 0xB3721130, CComplexComboBox );
REGISTER_SAVELOAD_CLASS( 0xB0815158, CEmptyOptionsUI );
REGISTER_SAVELOAD_CLASS( 0xB3527160, CProfileOptionsUI );	// release-new profile-management tab
REGISTER_SAVELOAD_CLASS( 0xB3728180, CProfileDeleteDlg );	// release-new delete-confirm dialog
using namespace NGame;
REGISTER_SAVELOAD_CLASS( 0xB081515A, COptionsInterface );
////////////////////////////////////////////////////////////////////////////////////////////////////
// Register the gameplay + controls option vars with their retail defaults so the screens open with the
// right state and the "Default" button restores sensible values.  In the release these are owned by
// scattered consumer subsystems (iMainInit/wMainInit/iMissionUIInit/...) that are absent or unwired in
// this tree; here they carry no handler -- they persist to config and drive the Options UI only.
// cheat_blood is already registered (wDumbUnit.cpp) with its real BloodHandler, so it is NOT re-listed.
////////////////////////////////////////////////////////////////////////////////////////////////////
START_REGISTER(iOptionsMenu)
	REGISTER_VAR("ui_weapon_comparison",0,1.0f,true)
	REGISTER_VAR("ui_keyboard_help",0,1.0f,true)
	REGISTER_VAR("input_mac_numpad",0,1.0f,true)
	REGISTER_VAR("game_other_turn_speed",0,1.0f,true)
	REGISTER_VAR( "ui_showicons",              0, 1.0f, true )
	REGISTER_VAR( "ui_showhints",              0, 1.0f, true )
	// retail iMissionUIInit @0x215b90: bShowAcks / bShowAcksSubtitles, both default 1.0 (on) --
	// gate the ack face-mirror (CMissionUI::PlayAckEvent @0x211930) and the ack subtitle band
	// (CAckView::Set @0x210e10).
	REGISTER_VAR( "ui_charresponses",          0, 1.0f, true )
	REGISTER_VAR( "ui_charresponsessubtitles", 0, 1.0f, true )
	REGISTER_VAR( "game_autosaves",            0, 1.0f, true )
	REGISTER_VAR( "game_pathinrealtime",       0, 1.0f, true )
	REGISTER_VAR( "game_dblclkmoveinrealtime", 0, 0.0f, true )
	REGISTER_VAR( "ui_tooltipdelay",           0, 0.1f, true )
	REGISTER_VAR( "ui_showtooltips",           0, 1.0f, true )   // retail UIInterfaceInit @0x71e630 registers both tooltip vars
	REGISTER_VAR( "game_invertturnx",          0, 0.0f, true )
	REGISTER_VAR( "game_invertturny",          0, 0.0f, true )
	REGISTER_VAR( "game_invertscrollx",        0, 0.0f, true )
	REGISTER_VAR( "game_invertscrolly",        0, 0.0f, true )
	// gfx_block_buffering moved to GSceneInternal.cpp (retail registers it there, VarBoolHandler-bound)
	REGISTER_VAR( "game_camerasensivity",      0, 1.0f, true )
	REGISTER_VAR( "game_scrollsensivity",      0, 1.0f, true )
	REGISTER_VAR( "game_selectionsensivity",   0, 1.0f, true )
	REGISTER_VAR( "game_profile",              0, NGlobal::CValue( L"default" ), true )   // active profile name (release stores it here)
FINISH_REGISTER
