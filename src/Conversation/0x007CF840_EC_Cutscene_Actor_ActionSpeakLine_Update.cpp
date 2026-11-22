#include <xmmintrin.h>
namespace std { class wstring { public: char pad[28]; wstring(); wstring(const wstring&); ~wstring(); const wchar_t* c_str() const { if (*(const unsigned*)&pad[24] >= 8) return *(const wchar_t**)&pad[4]; return (const wchar_t*)&pad[4]; } }; }
namespace ECBase { typedef std::wstring ECString; }
class LocString { public: std::wstring* GetText(); int pad[4]; };
class SoundEventInstance { public: bool IsPlaying(int); void Set3DPosition(void*); void SetOrientationFromQuat(const float*); void SetReverbPresetName(const std::wstring&); bool Start(volatile int,bool); };
class CCArea { public: void GetReverbPresetAtPoint(float*,std::wstring*); };
class FacialAnimationPlayer { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual bool vf18(void*,void*,SoundEventInstance*,int,int); virtual void vf1c(); virtual void vf20(); virtual bool vf24(); virtual void vf28(); virtual void vf2c(void*,void*,double,int); };
namespace FacialAnimation { class FacialAnimationManager { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual bool LoadAnimSet(void*); static FacialAnimationManager* Get(); }; }
class EclipseGame { public: static EclipseGame* Get(); bool IsCapturingMovie(); };
class GameModeCutscene { public: void SetSubtitle(void*,bool); void ClearSubtitle(ECBase::ECString*); };
class GameModeDialog { public: void SetNPCLine(void*,int); };
struct GameModes { int pad[4]; GameModeDialog* dialog; GameModeCutscene* cutscene; };
class GameModeController { public: int GetGameMode(); int pad[0x58/4]; GameModes* modes; };
class CCObject { public: int pad[0xb8/4]; std::wstring tagText; };
class CClientExoApp { public: int pad[0x114/4]; GameModeController* gameModeController; CCObject* GetObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class Stub { public: static bool ReturnFalse(); };
class EngineServices { public: static void* GetLog(); };
class ECLog { public: static void Log(void*,const wchar_t*,int,unsigned short,const wchar_t*,...); };
namespace GUI { void __fastcall InvokeConversationOnNPCLineFinished(GameModeDialog* dialog); }
struct CutscenePlayer { CCArea* area; int pad04[10]; std::wstring name; int pad48[(0x94-0x48)/4]; int state; int pad98[(0xe8-0x98)/4]; int speakingLines; int padec[(0x118-0xec)/4]; bool paused; };
namespace EC { namespace Cutscene { class Actor { public:
 void* GetPosition(void*); float* GetOrientation(void*); FacialAnimationPlayer* GetFacialAnimationPlayer(); CCObject* GetMappedCreature();
 class ActionSpeakLine { public: virtual void vf00(); virtual void Update(float,float); int pad04[3]; Actor* actor; int pad14[5]; int unk28[5]; int unk3c; int unk40; int unk44[5]; int unk58; int unk5c; unsigned char unk60; bool unk61; unsigned char unk62,pad63; SoundEventInstance* unk64; int unk68; bool unk6c; char pad6d[3]; LocString text; };
 int pad0[0x150/4]; CutscenePlayer* player; int pad154[(0x1bc-0x154)/4]; unsigned boundPlaceableId;
}; } }
// FUNCTION: 0x007CF840
void EC::Cutscene::Actor::ActionSpeakLine::Update(float dt,float tLocal) {
 __declspec(align(16)) struct { float x,y,z,w; } pos;
 if (tLocal < 0.001 && tLocal-dt <= 0.0 && !actor->player->paused) {
  if (!unk60) {
   unk60=1;
   if (unk64 && actor->player->area) { actor->GetPosition(&pos); std::wstring reverb; actor->player->area->GetReverbPresetAtPoint(&pos.x,&reverb); unk64->SetReverbPresetName(reverb); }
   if (unk3c && unk58 && !unk6c && FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(unk28)) {
    FacialAnimationPlayer* p=actor->GetFacialAnimationPlayer();
    if (p) { SoundEventInstance* sound = EclipseGame::Get() && EclipseGame::Get()->IsCapturingMovie() ? 0 : unk64; if (p->vf18(unk28,unk44,sound,unk68,0)) unk61=1; }
   }
   if (!unk61) { if (unk64) { unk64->Set3DPosition(actor->GetPosition(&pos)); unk64->SetOrientationFromQuat(actor->GetOrientation(&pos)); if (!unk64->IsPlaying(1) && unk64->Start(0,false)) unk61=1; } }
   if (unk61) ++actor->player->speakingLines;
   if (actor->player->state==3 && g_clientExoApp) {
    std::wstring line(*text.GetText());
    CCObject* obj = actor->boundPlaceableId != (unsigned)-1 ? g_clientExoApp->GetObjectById(actor->boundPlaceableId) : actor->GetMappedCreature();
    GameModeController* controller=g_clientExoApp->gameModeController;
    if (controller->GetGameMode()==5) { GameModeCutscene* mode = controller->modes->cutscene; mode->SetSubtitle(&line,unk61); }
    else if (controller->GetGameMode()==4) { GameModeDialog* mode = controller->modes->dialog; mode->SetNPCLine(&line,unk61); }
    if (Stub::ReturnFalse()) { const wchar_t* tag; if (!obj) tag=L""; else tag=obj->tagText.c_str(); ECLog::Log(EngineServices::GetLog(),L".\\ccutscene.cpp",0x2555,0x2b,L"RESREF: %ls STATEMENT (%ls): %ls",actor->player->name.c_str(),tag,text.GetText()->c_str()); }
   }
  }
 } else if (actor->player->state==5 && actor->player->paused && unk3c && unk58 && !unk6c && FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(unk28)) { FacialAnimationPlayer* p=actor->GetFacialAnimationPlayer(); if (p) p->vf2c(unk28,unk44,(double)tLocal,unk68); }
 if (unk61) { if (unk64 && unk64->IsPlaying(1)) unk62=1; else { FacialAnimationPlayer* player; if (unk62 || (player=actor->GetFacialAnimationPlayer()) == 0 || !player->vf24()) { --actor->player->speakingLines; unk61=0; if (actor->player->state==3 && g_clientExoApp) { GameModeController* controller=g_clientExoApp->gameModeController; if (controller->GetGameMode()==5) { GameModeCutscene* mode=controller->modes->cutscene; mode->ClearSubtitle(text.GetText()); } else if (controller->GetGameMode()==4) GUI::InvokeConversationOnNPCLineFinished(controller->modes->dialog); } } } }
}







