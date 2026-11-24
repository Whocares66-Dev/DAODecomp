#include "ECBase/ECString.h"

namespace SmartData { class Attribute { public: int pad[4]; int Get(); }; }
class CCModule { public: int unk0; SmartData::Attribute attr; };
class AIMaster { public: int AddEventDeltaTime(int,int,int,int,int,int); };
class CClientExoApp { public: int pad[0x1ac/4]; AIMaster* aiMaster; CCModule* GetModule(); };
extern CClientExoApp* g_clientExoApp;
class EclipseGame { public: static int Get(); };
class CScriptEvent { public: int pad[8]; int type; int creator; int rest[10]; CScriptEvent(); };
class CommitOptionsMessage;
class CClientOptions { public: void SaveToDragonAgeIni(); void ApplyChangedOptions(); void SendOptionTelemetry(unsigned, const ECBase::ECString&, unsigned); void CopyToSaved(bool); bool HandleMessage_CommitOptionsMessage(CommitOptionsMessage*); };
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
  {SendOptionTelemetry(0, "DifficultyLevel", 0x4f7c8); }
  {SendOptionTelemetry(0, "PlotAssist", 0x4f7cb); }
  {SendOptionTelemetry(0, "ShowGore", 0x4f7c9); }
  {SendOptionTelemetry(0, "ShowTutorials", 0x4f7ca); }
  {SendOptionTelemetry(0, "AutoPauseCombat", 0x4f7cd); }
  {SendOptionTelemetry(0, "AutoSave", 0x4f7ce); }
  {SendOptionTelemetry(0, "SubtitlesLevel", 0x4f7cf); }
  {SendOptionTelemetry(0, "ShowPartyDamageNumbers", 0x4f7d3); }
  {SendOptionTelemetry(0, "ShowHostileDamageNumbers", 0x4f7d4); }
  {SendOptionTelemetry(0, "ShowSpecialMoveFloaties", 0x601f5); }
  {SendOptionTelemetry(1, "EnableOnlineAutoLogin", 0x5c001); }
  {SendOptionTelemetry(1, "EnableOnlineTelemetry", 0x5c002); }
  {SendOptionTelemetry(1, "AutoDownloadOffers", 0x5c003); }
  {SendOptionTelemetry(1, "InstallPromptInGame", 0x5c004); }
  {SendOptionTelemetry(1, "AutoScreenshots", 0x5c203); }
  {SendOptionTelemetry(1, "AutoScreenshotsNotification", 0x61558); }
  {SendOptionTelemetry(1, "AutoUploadScreenshot", 0x5c006); }
  {SendOptionTelemetry(1, "AutoUploadAchievements", 0x5c007); }
  {SendOptionTelemetry(1, "AutoUploadProfile", 0x5c008); }
  {SendOptionTelemetry(1, "AutoUploadStats", 0x5c009); }
  {SendOptionTelemetry(2, "InvertXAxis", 0x4f7d7); }
  {SendOptionTelemetry(2, "InvertYAxis", 0x4f7d8); }
  {SendOptionTelemetry(2, "SwapMouseButtons", 0x601f6); }
  {SendOptionTelemetry(3, "SFXDisabled", 0x4f7d9); }
  {SendOptionTelemetry(3, "MusicDisabled", 0x4f7da); }
  {SendOptionTelemetry(3, "DialogDisabled", 0x4f7db); }
  {SendOptionTelemetry(3, "UseStereoSound", 0x61c7f); }
  {SendOptionTelemetry(3, "SoundFXVolume", 0x4f7dc); }
  {SendOptionTelemetry(3, "DialogVolume", 0x4f7dd); }
  {SendOptionTelemetry(3, "MusicVolume", 0x4f7de); }
  {SendOptionTelemetry(4, "FullScreen", 0x4f7df); }
  {SendOptionTelemetry(4, "UseVSync", 0x4f7e2); }
  {SendOptionTelemetry(4, "Gamma", 0x4f7e6); }
  {SendOptionTelemetry(4, "TexturePack", 0x5bfff); }
  {SendOptionTelemetry(4, "GraphicsDetailLevel", 0x5aa23); }
  {SendOptionTelemetry(4, "ForceLowSettings", 0x5bffe); }
  {SendOptionTelemetry(4, "EnableFrameBufferEffects", 0x4f7eb); }
  {SendOptionTelemetry(4, "AntialiasingLevel", 0x4f7f0); }
 }
 CopyToSaved(false); return true;
}


