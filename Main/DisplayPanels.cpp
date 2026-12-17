#include "StdAfx.h"
#include "Interface.h"
#include "DisplayLayout.h"
#include "DisplayOptions.h"
#include "GameplayConvenience.h"
#include "../Input/Bind.h"
#include "GInit.h"
#include "../MiscDll/Commands.h"
#include <cwctype>
#include "../DBFormat/RemasterStrings.h"

namespace NUI {
class CConveniencePanel: public CWindow {
  OBJECT_BASIC_METHODS(CConveniencePanel);
public:
  CConveniencePanel() {}
  explicit CConveniencePanel(const SWindowInfo& info):CWindow(info) {}
  bool ProcessMessage(const SEvent& event) override {
    if(event.nEvent==EVENT_NOTIFY && GetInterface()->HandleConvenienceMessage(event))return true;
    return CWindow::ProcessMessage(event);
  }
};
namespace {
CWindow* Panel(CInterface* ui, const char* id, int height) {
  CWindow* old = ui->GetChildByID(id);
  if (IsValid(old)) { old->ShowWindow(SWTYPE_SHOW); return old; }
  const SWindowInfo info(ui,SPoint(240,(768-height)/2),SPoint(544,height),id,
      STYLE_ENABLED | STYLE_VISIBLE | STYLE_TOPMOST | STYLE_MODAL);
  CWindow* panel=std::string(id)=="convenience_settings" || std::string(id)=="keyboard_help" ?
      static_cast<CWindow*>(new CConveniencePanel(info)):new CWindow(info);
  panel->EnableAdaptiveLayout();
  auto* background = new CImage(SWindowInfo(panel, SPoint(0,0), SPoint(544,height), "background",
      STYLE_ENABLED | STYLE_VISIBLE | STYLE_TRANSPARENT | STYLE_BOTTOMMOST));
  const bool confirmation=std::string(id)=="display_confirmation" || std::string(id)=="convenience_settings" || std::string(id)=="keyboard_help";
  background->SetColor(confirmation?NGfx::SPixel8888(216,203,175,255):NGfx::SPixel8888(12,16,20,245));
  if(confirmation) {
    const SPoint positions[]={SPoint(0,0),SPoint(0,height-3),SPoint(0,3),SPoint(541,3)};
    const SPoint sizes[]={SPoint(544,3),SPoint(544,3),SPoint(3,height-6),SPoint(3,height-6)};
    for(int i=0;i<4;++i) {
      auto* border=new CImage(SWindowInfo(panel,positions[i],sizes[i],"border",STYLE_ENABLED|STYLE_VISIBLE|STYLE_TRANSPARENT));
      border->SetColor(NGfx::SPixel8888(89,58,39,255));
    }
  }
  panel->ShowWindow(SWTYPE_SHOW);
  return panel;
}
void Label(CWindow* parent, const char* id, int y, const wstring& text) {
  CText* label = dynamic_cast<CText*>(parent->GetChildByID(id));
  if (!IsValid(label)) label = new CText(SWindowInfo(parent, SPoint(16,y), SPoint(512,id==std::string("countdown")?64:32),id,
      STYLE_VISIBLE | STYLE_ENABLED | STYLE_TRANSPARENT));
  if (label->GetText()!=text) label->SetText(text);
}
void Button(CWindow* parent, const char* id, int y, const wstring& text) {
  CButton* button = dynamic_cast<CButton*>(parent->GetChildByID(id));
  if (!IsValid(button)) {
    button = new CButton(SWindowInfo(parent,SPoint(16,y),SPoint(512,34),id));
    CText* label = new CText(SWindowInfo(button,SPoint(8,0),SPoint(496,34),"caption",
        STYLE_VISIBLE | STYLE_ENABLED | STYLE_TRANSPARENT));
    label->SetText(text);
  } else {
    CText* label = dynamic_cast<CText*>(button->GetChildByID("caption"));
    if (IsValid(label) && label->GetText()!=text) label->SetText(text);
  }
}
void NativeButton(CWindow* parent, const char* id, int y, const wstring& text) {
  if(IsValid(parent->GetChildByID(id))) return;
  auto* button=new CButton(SWindowInfo(parent,SPoint(16,y),SPoint(512,36),id));
  button->AddTextState(0,GetDBString(4404)+L"<center>"+text);
  button->AddTextState(1,GetDBString(4405)+L"<center>"+text);
  button->AddTextState(2,GetDBString(4405)+L"<center>"+text);
}
}
void CInterface::ShowDisplayOptions() {
  ResetMouseCapture();
  Panel(this,"display_settings",300);
  UpdateDisplayPanels();
}
void CInterface::UpdateDisplayPanels() {
  CWindow* settings=GetChildByID("display_settings");
  if (IsValid(settings) && settings->GetStyle(STYLE_VISIBLE)) {
    BringWindowToTop(settings);
    Label(settings,"title",12,L"<font size=22pt>Display and interface");
    const int mode=NGlobal::GetVar("gfx_fullscreen",1).GetInt();
    Button(settings,"display_mode",58,mode==2?L"<font size=18pt>Window mode: Borderless":mode==1?L"<font size=18pt>Window mode: Fullscreen":L"<font size=18pt>Window mode: Window");
    WCHAR text[256];
    const float percent=NGlobal::GetVar("ui_scale",0).GetFloat();
    const auto& m=S2Platform::Display();
    if (percent<=0) swprintf(text,256,L"<font size=18pt>UI scale: Auto (applied %.0f%%)",m.uiScale/m.displayScale*100);
    else swprintf(text,256,L"<font size=18pt>UI scale: %.0f%% (applied %.0f%%)",percent,m.uiScale/m.displayScale*100);
    Button(settings,"display_scale",102,text);
    Button(settings,"display_fonts",146,NGlobal::GetVar("ui_vector_fonts",1).GetFloat()!=0 ? L"<font size=18pt>Fonts: Vector" : L"<font size=18pt>Fonts: Original bitmap");
    Label(settings,"hint",193,L"<font size=14pt>Click a setting to change it. Scale is limited to fit the UI.");
    Button(settings,"display_close",246,L"<font size=18pt><center>Close");
  }
  const int seconds=NGScene::DisplayChangeSeconds();
  CWindow* confirmation=GetChildByID("display_confirmation");
  if(seconds>0) {
    confirmation=Panel(this,"display_confirmation",220);
    BringWindowToTop(confirmation);
    WCHAR text[256]; swprintf(text,256,NDb::RemasterString("panels.keep_this_display_mode_reverting").c_str(),seconds);
    Label(confirmation,"countdown",20,GetDBString(4402)+L"<center>"+text);
    NativeButton(confirmation,"display_keep",92,NDb::RemasterString("panels.keep_enter"));
    NativeButton(confirmation,"display_revert",140,NDb::RemasterString("panels.revert_escape"));
  } else if(IsValid(confirmation)) confirmation->SetStyle(STYLE_VISIBLE,false);
}
bool CInterface::HandleDisplayMessage(const SEvent& event) {
  if(event.nEvent==EVENT_WINKEY) {
    if(NGScene::DisplayChangeSeconds()>0 && (event.nVal==13 || event.nVal==27)) {
      if(event.nVal==13) NGScene::ConfirmDisplayChange(); else NGScene::RevertDisplayChange();
      UpdateDisplayPanels(); return true;
    }
    CWindow* settings=GetChildByID("display_settings");
    if(event.nVal==27 && IsValid(settings) && settings->GetStyle(STYLE_VISIBLE)) {
      settings->SetStyle(STYLE_VISIBLE,false); return true;
    }
  }
  if(event.nEvent!=EVENT_NOTIFY) return false;
  const auto& id=event.szID;
  if(id=="display_keep") NGScene::ConfirmDisplayChange();
  else if(id=="display_revert") NGScene::RevertDisplayChange();
  else if(id=="display_close") { CWindow* panel=GetChildByID("display_settings"); if(IsValid(panel)) panel->SetStyle(STYLE_VISIBLE,false); }
  else if(id=="display_mode") {
    NGScene::BeginDisplayChange();
    NGlobal::SetVar("gfx_fullscreen",(NGlobal::GetVar("gfx_fullscreen",1).GetInt()+1)%3);
    if(!NGScene::SetModeFromConfig(false)) NGScene::RevertDisplayChange();
  } else if(id=="display_scale") {
    const int choices[]={0,75,100,125,150,200};
    const int old=static_cast<int>(NGlobal::GetVar("ui_scale",0).GetFloat());
    int next=0; for(int i=0;i<6;++i) if(choices[i]==old) next=choices[(i+1)%6];
    NGlobal::SetVar("ui_scale",static_cast<float>(next));
    S2Platform::UpdateDisplay(static_cast<float>(next));
  } else if(id=="display_fonts") NGlobal::SetVar("ui_vector_fonts",NGlobal::GetVar("ui_vector_fonts",1).GetFloat()!=0?0.0f:1.0f);
  else return false;
  UpdateDisplayPanels(); return true;
}

namespace {
struct HelpCommand {const char* command;const char* text;};
const HelpCommand helpCommands[]={
 {"attack","keys.attack"},{"move","keys.move"},
 {"firstaid","keys.firstaid"},{"usetool","keys.usetool"},
 {"setmine","keys.setmine"},{"dropcorpse","keys.dropcorpse"},
 {"showitems","keys.showitems"},{"show_info","keys.show_info"},
 {"hide","keys.hide"},{"focus_unit","keys.focus_unit"},
 {"center","keys.center"},{"character","keys.character"},
 {"clues","keys.clues"},{"objectives","keys.objectives"},
 {"nextenemy","keys.nextenemy"},{"slot_next","keys.slot_next"},
 {"gamemenu","keys.gamemenu"},{"loadmenu","keys.loadmenu"},
 {"pose_crawl","keys.pose_crawl"},{"pose_crouch","keys.pose_crouch"},
 {"pose_normal","keys.pose_normal"},{"pose_run","keys.pose_run"},{"pose_strafe","keys.pose_strafe"},
 {"select_all","keys.select_all"},{"select_all_units","keys.select_all_units"},
 {"deselect","keys.deselect"},{"continue","keys.continue"},
 {"skip","keys.skip"},{"skipScript","keys.skipScript"},{"skipScriptPart","keys.skipScriptPart"},
 {"floor_slider","keys.floor_slider"},{"unit_rotate","keys.unit_rotate"},
 {"cursor_x","keys.cursor_x"},{"cursor_y","keys.cursor_y"},
 {"scroll","keys.scroll"},{"leftbutton_down","keys.leftbutton_down"},{"rightbutton_down","keys.rightbutton_down"},
 {"hero_next","keys.hero_next"},{"hero_prev","keys.hero_prev"},
 {"endofturn","keys.endofturn"},{"startofturn","keys.startofturn"},
 {"inventory","keys.inventory"},{"pause","keys.pause"},
 {"next_floor","keys.next_floor"},{"prev_floor","keys.prev_floor"},
 {"hitlocation_head","keys.hitlocation_head"},{"hitlocation_body","keys.hitlocation_body"},
 {"hitlocation_larm","keys.hitlocation_larm"},{"hitlocation_rarm","keys.hitlocation_rarm"},
 {"hitlocation_lleg","keys.hitlocation_lleg"},{"hitlocation_rleg","keys.hitlocation_rleg"},
 {"weapon_reload","keys.weapon_reload"},{"weapon_snapshot","keys.weapon_snapshot"},
 {"weapon_aimedshot","keys.weapon_aimedshot"},{"weapon_carefulshot","keys.weapon_carefulshot"},
 {"weapon_shortburst","keys.weapon_shortburst"},{"weapon_longburst","keys.weapon_longburst"},
 {"weapon_snipeshot","keys.weapon_snipeshot"},{"weapon_prevmode","keys.weapon_prevmode"},
 {"weapon_nextmode","keys.weapon_nextmode"},{"save","keys.save"},
 {"load","keys.load"},{"savemenu","keys.savemenu"},
 {"loadgame","keys.loadmenu"},{"mainmenu","keys.gamemenu"},
 {"camera_zoom","keys.camera_zoom"},{"camera_forward","keys.camera_forward"},
 {"camera_strafe","keys.camera_strafe"},{"camera_rotate","keys.camera_rotate"},
 {"camera_pitch","keys.camera_pitch"},{"confirm","keys.confirm"},
 {"camera_fps_pitch","keys.camera_fps_pitch"},
 {"camera_fps_rotate","keys.camera_fps_rotate"},
 {"cancel","keys.cancel"},{"exitgame","keys.exitgame"},
 {"console","keys.console"},{"screenshot","keys.screenshot"},{"showfps","keys.showfps"}
};
wstring HelpCaption(const string& command) {
 for(const auto& entry:helpCommands) if(command==entry.command) return NDb::RemasterString(entry.text);
 if(command.size()==6 && command.substr(0,5)=="hero_") return wstring(NDb::RemasterString("panels.soldier"))+wchar_t(command.back());
 wstring text(command.begin(),command.end());for(auto& c:text) if(c==L'_')c=L' ';
 if(!text.empty())text[0]=std::towupper(text[0]);return text;
}
wstring HelpKey(const string& key) {
 if(key=="LCTRL" || key=="RCTRL")return L"Ctrl";
 if(key=="LSHIFT" || key=="RSHIFT")return L"Shift";
 if(key=="LALT" || key=="RALT")return L"Alt";
 if(key.substr(0,4)=="NUM_")return L"Numpad "+wstring(key.begin()+4,key.end());
 if(key=="MOUSE_AXIS_Z")return NDb::RemasterString("panels.mouse_wheel");
 if(key=="MOUSE_AXIS_X")return NDb::RemasterString("panels.mouse_horizontal");
 if(key=="MOUSE_AXIS_Y")return NDb::RemasterString("panels.mouse_vertical");
 if(key=="MOUSE_BUTTON0")return NDb::RemasterString("panels.left_mouse");
 if(key=="MOUSE_BUTTON1")return NDb::RemasterString("panels.right_mouse");
 if(key=="MOUSE_BUTTON2")return NDb::RemasterString("panels.middle_mouse");
 return wstring(key.begin(),key.end());
}
bool VisiblePanel(CInterface* ui,const char* id) {auto* panel=ui->GetChildByID(id);return IsValid(panel)&&panel->GetStyle(STYLE_VISIBLE);}
void HidePanel(CInterface* ui,const char* id) {auto* panel=ui->GetChildByID(id);if(IsValid(panel))panel->SetStyle(STYLE_VISIBLE,false);}
}
void CInterface::ShowConvenienceOptions() {
 ResetMouseCapture();Panel(this,"convenience_settings",400);UpdateConveniencePanels();
}
void CInterface::ShowKeyboardHelp() {
 ResetMouseCapture();keyboardHelpPage=0;Panel(this,"keyboard_help",680);UpdateConveniencePanels();
}
void CInterface::UpdateConveniencePanels() {
 if(VisiblePanel(this,"convenience_settings")) {
  CWindow* panel=GetChildByID("convenience_settings");BringWindowToTop(panel);
  Label(panel,"title",12,GetDBString(4402)+L"<color=FF392619><left>"+((wstring(L"<center>")+NDb::RemasterString("panels.convenience"))));
  const auto toggle=[&](const char* id,int y,const char* variable,const char* caption) {
   wstring text=NDb::RemasterString(caption);text+=NGlobal::GetVar(variable,1).GetInt()?(NDb::RemasterString("panels.on")):(NDb::RemasterString("panels.off"));
   Button(panel,id,y,GetDBString(4402)+L"<color=FF392619><left>"+text);
  };
  toggle("convenience_compare",58,"ui_weapon_comparison","panels.compare_weapons");
  toggle("convenience_help",102,"ui_keyboard_help","panels.f1_keyboard_reference");
  int speed=NGlobal::GetVar("game_other_turn_speed",1).GetInt();
  const wstring speedText=speed==2?L"\u00d7" L"2":speed==3?L"\u00d7" L"3":speed==4?L"\u00d7" L"4":NDb::RemasterString("panels.normal_speed");
  wchar_t text[160];swprintf(text,160,NDb::RemasterString("panels.other_turns").c_str(),speedText.c_str());
  Button(panel,"convenience_speed",146,GetDBString(4402)+L"<color=FF392619><left>"+text);
  Label(panel,"speed_hint",186,GetDBString(4402)+L"<color=FF392619><left>"+(NDb::RemasterString("panels.single_player_turn_based_play")));
#if defined(__APPLE__)
  toggle("convenience_numpad",220,"input_mac_numpad","panels.command_digits_as_numpad");
#endif
  Button(panel,"convenience_keys",264,GetDBString(4402)+L"<color=FF392619><left>"+(NDb::RemasterString("panels.keyboard_reference_button")));
  Button(panel,"convenience_close",344,GetDBString(4402)+L"<color=FF392619><left>"+((wstring(L"<center>")+NDb::RemasterString("panels.close"))));
 }
 if(!VisiblePanel(this,"keyboard_help"))return;
 CWindow* panel=GetChildByID("keyboard_help");BringWindowToTop(panel);
 vector<string> commands;NInput::GetBoundCommands(&commands);
 vector<pair<wstring,wstring>> rows;
 for(const auto& command:commands) {
  list<NInput::SBind> binds;NInput::GetBind(command,&binds);
  for(const auto& bind:binds) {
   if(!bind.szSection.empty() && bind.szSection!="game" && bind.szSection!="menu")continue;
   if(bind.eType==NInput::MTYPE_EVENT_UP) continue; // release half of the same key
   wstring keys;
   for(const auto& key:bind.controlsSet) {if(!keys.empty()) keys+=L" + ";keys+=HelpKey(key);}
   if(bind.eType==NInput::MTYPE_SLIDER_MINUS)keys=L"\u2212 "+keys;
   else if(bind.eType==NInput::MTYPE_SLIDER)keys=L"+ "+keys;
   const wstring caption=HelpCaption(command);
   if(std::find(rows.begin(),rows.end(),make_pair(caption,keys))==rows.end())rows.emplace_back(caption,keys);
  }
 }
 const int perPage=12,pages=Max(1,(int(rows.size())+perPage-1)/perPage);
 keyboardHelpPage=Clamp(keyboardHelpPage,0,pages-1);
 wchar_t title[160];swprintf(title,160,(L"<center>"+NDb::RemasterString("panels.keyboard_reference_title")).c_str(),keyboardHelpPage+1,pages);
 Label(panel,"title",12,GetDBString(4402)+L"<color=FF392619><left>"+title);
 for(int i=0;i<perPage;++i) {
  char id[32];sprintf(id,"key_row_%d",i);const int index=keyboardHelpPage*perPage+i;
  const wstring text=index<int(rows.size())?rows[index].first+L": <color=FF7A321F>"+rows[index].second:L"";
  CText* line=dynamic_cast<CText*>(panel->GetChildByID(id));
  if(!line)line=new CText(SWindowInfo(panel,SPoint(16,57+i*38),SPoint(512,38),id,STYLE_ENABLED|STYLE_VISIBLE|STYLE_TRANSPARENT));
  line->SetText(GetDBString(4402)+L"<color=FF392619><left>"+L"<font size=14pt>"+text);
 }
#if defined(__APPLE__)
 Label(panel,"mac_hint",518,GetDBString(4402)+L"<color=FF392619><left>"+L"<font size=14pt>Command + 0\u20269 \u2192 numpad; Command + = / \u2212 \u2192 + / \u2212");
#else
 Label(panel,"hint",518,GetDBString(4402)+L"<color=FF392619><left>"+(NDb::RemasterString("panels.shows_the_current_key_bindings")));
#endif
 Button(panel,"keys_previous",562,GetDBString(4402)+L"<color=FF392619><left>"+((wstring(L"<center>")+NDb::RemasterString("panels.previous_page"))));
 Button(panel,"keys_next",600,GetDBString(4402)+L"<color=FF392619><left>"+((wstring(L"<center>")+NDb::RemasterString("panels.next_page"))));
 Button(panel,"keys_close",638,GetDBString(4402)+L"<color=FF392619><left>"+((wstring(L"<center>")+NDb::RemasterString("panels.close_esc_f1"))));
}
bool CInterface::HandleConvenienceMessage(const SEvent& event) {
 if(event.nEvent==EVENT_WINKEY) {
  if(VisiblePanel(this,"keyboard_help") && (event.nVal==27 || event.nVal==112)) {HidePanel(this,"keyboard_help");return true;}
  if(VisiblePanel(this,"convenience_settings") && event.nVal==27) {HidePanel(this,"convenience_settings");return true;}
  if(event.nVal==112 && NGlobal::GetVar("ui_keyboard_help",1).GetInt()) {
   // Respect a player's own F1 binding. The reference is also in Settings.
   vector<string> commands;NInput::GetBoundCommands(&commands);
   for(const auto& command:commands) {list<NInput::SBind> binds;NInput::GetBind(command,&binds);
    for(const auto& bind:binds) if(std::find(bind.controlsSet.begin(),bind.controlsSet.end(),string("F1"))!=bind.controlsSet.end())return false;}
   ShowKeyboardHelp();return true;
  }
 }
 if(event.nEvent!=EVENT_NOTIFY)return false;
 const auto& id=event.szID;
 const char* variable=id=="convenience_compare"?"ui_weapon_comparison":id=="convenience_help"?"ui_keyboard_help":id=="convenience_numpad"?"input_mac_numpad":nullptr;
 if(variable)NGlobal::SetVar(variable,NGlobal::GetVar(variable,1).GetInt()?0:1);
 else if(id=="convenience_speed") {const int speed=NGlobal::GetVar("game_other_turn_speed",1).GetInt();NGlobal::SetVar("game_other_turn_speed",speed>=1&&speed<4?speed+1:1);}
 else if(id=="convenience_keys")ShowKeyboardHelp();
 else if(id=="convenience_close")HidePanel(this,"convenience_settings");
 else if(id=="keys_close")HidePanel(this,"keyboard_help");
 else if(id=="keys_previous")--keyboardHelpPage;
 else if(id=="keys_next")++keyboardHelpPage;
 else return false;
 if(variable || id=="convenience_speed")NGlobal::SaveConfig(".\\cfg\\config.cfg");
 UpdateConveniencePanels();return true;
}
}

using NUI::CConveniencePanel;
REGISTER_SAVELOAD_CLASS(0x53324350,CConveniencePanel)
