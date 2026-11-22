namespace std { class wstring { int pad[7]; public: wstring(const char*); ~wstring(); }; }
namespace SmartData { class Attribute { public: int pad[4]; int Get(); }; }
class CCModule { public: int unk0; SmartData::Attribute attr; };
class AIMaster { public: int AddEventDeltaTime(int,int,int,int,int,int); };
class CClientExoApp { public: int pad[0x1ac/4]; AIMaster* aiMaster; CCModule* GetModule(); };
extern CClientExoApp* g_clientExoApp;
class EclipseGame { public: static int Get(); };
class CScriptEvent { public: int pad[8]; int type; int creator; int rest[10]; CScriptEvent(); };
class CommitOptionsMessage;
class CClientOptions { public: void SaveToDragonAgeIni(); void ApplyChangedOptions(); void SendOptionTelemetry(unsigned, const std::wstring&, unsigned); void CopyToSaved(bool); bool HandleMessage_CommitOptionsMessage(CommitOptionsMessage*); };
// FUNCTION: 0x005E6B60
bool CClientOptions::HandleMessage_CommitOptionsMessage(CommitOptionsMessage*) {
 SaveToDragonAgeIni(); ApplyChangedOptions();
 if (g_clientExoApp && g_clientExoApp->GetModule()) {
  AIMaster* ai = g_clientExoApp->aiMaster;
  if (ai) {
  CCModule* module = g_clientExoApp->GetModule();
  int id = module->attr.Get();
  CScriptEvent* event = new CScriptEvent;
  event->type = 0x60; event->creator = id;
  ai->AddEventDeltaTime(0,0,id,id,10,(int)event);
 } }
 if (EclipseGame::Get()) {
  { std::wstring name("DifficultyLevel"); SendOptionTelemetry(0, name, 0x4f7c8); }
  { std::wstring name("PlotAssist"); SendOptionTelemetry(0, name, 0x4f7cb); }
  { std::wstring name("ShowGore"); SendOptionTelemetry(0, name, 0x4f7c9); }
  { std::wstring name("ShowTutorials"); SendOptionTelemetry(0, name, 0x4f7ca); }
  { std::wstring name("AutoPauseCombat"); SendOptionTelemetry(0, name, 0x4f7cd); }
  { std::wstring name("AutoSave"); SendOptionTelemetry(0, name, 0x4f7ce); }
  { std::wstring name("SubtitlesLevel"); SendOptionTelemetry(0, name, 0x4f7cf); }
  { std::wstring name("ShowPartyDamageNumbers"); SendOptionTelemetry(0, name, 0x4f7d3); }
  { std::wstring name("ShowHostileDamageNumbers"); SendOptionTelemetry(0, name, 0x4f7d4); }
  { std::wstring name("ShowSpecialMoveFloaties"); SendOptionTelemetry(0, name, 0x601f5); }
  { std::wstring name("EnableOnlineAutoLogin"); SendOptionTelemetry(1, name, 0x5c001); }
  { std::wstring name("EnableOnlineTelemetry"); SendOptionTelemetry(1, name, 0x5c002); }
  { std::wstring name("AutoDownloadOffers"); SendOptionTelemetry(1, name, 0x5c003); }
  { std::wstring name("InstallPromptInGame"); SendOptionTelemetry(1, name, 0x5c004); }
  { std::wstring name("AutoScreenshots"); SendOptionTelemetry(1, name, 0x5c203); }
  { std::wstring name("AutoScreenshotsNotification"); SendOptionTelemetry(1, name, 0x61558); }
  { std::wstring name("AutoUploadScreenshot"); SendOptionTelemetry(1, name, 0x5c006); }
  { std::wstring name("AutoUploadAchievements"); SendOptionTelemetry(1, name, 0x5c007); }
  { std::wstring name("AutoUploadProfile"); SendOptionTelemetry(1, name, 0x5c008); }
  { std::wstring name("AutoUploadStats"); SendOptionTelemetry(1, name, 0x5c009); }
  { std::wstring name("InvertXAxis"); SendOptionTelemetry(2, name, 0x4f7d7); }
  { std::wstring name("InvertYAxis"); SendOptionTelemetry(2, name, 0x4f7d8); }
  { std::wstring name("SwapMouseButtons"); SendOptionTelemetry(2, name, 0x601f6); }
  { std::wstring name("SFXDisabled"); SendOptionTelemetry(3, name, 0x4f7d9); }
  { std::wstring name("MusicDisabled"); SendOptionTelemetry(3, name, 0x4f7da); }
  { std::wstring name("DialogDisabled"); SendOptionTelemetry(3, name, 0x4f7db); }
  { std::wstring name("UseStereoSound"); SendOptionTelemetry(3, name, 0x61c7f); }
  { std::wstring name("SoundFXVolume"); SendOptionTelemetry(3, name, 0x4f7dc); }
  { std::wstring name("DialogVolume"); SendOptionTelemetry(3, name, 0x4f7dd); }
  { std::wstring name("MusicVolume"); SendOptionTelemetry(3, name, 0x4f7de); }
  { std::wstring name("FullScreen"); SendOptionTelemetry(4, name, 0x4f7df); }
  { std::wstring name("UseVSync"); SendOptionTelemetry(4, name, 0x4f7e2); }
  { std::wstring name("Gamma"); SendOptionTelemetry(4, name, 0x4f7e6); }
  { std::wstring name("TexturePack"); SendOptionTelemetry(4, name, 0x5bfff); }
  { std::wstring name("GraphicsDetailLevel"); SendOptionTelemetry(4, name, 0x5aa23); }
  { std::wstring name("ForceLowSettings"); SendOptionTelemetry(4, name, 0x5bffe); }
  { std::wstring name("EnableFrameBufferEffects"); SendOptionTelemetry(4, name, 0x4f7eb); }
  { std::wstring name("AntialiasingLevel"); SendOptionTelemetry(4, name, 0x4f7f0); }
 }
 CopyToSaved(false); return true;
}


