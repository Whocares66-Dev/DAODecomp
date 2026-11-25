#include "Eclipse/IGraphicsInternal.h"
#include <string>
#include "Gff4/StructReader.h"
#include "CResRef.h"
#include "ArrivalPoint.h"
#include "GameModeLoadingState.h"
#include "EclipseGame.h"
#include "IGUISystem.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CSAreaList.h"
#include "CCModule.h"
#include "RIMTreeManager.h"
#include "ModuleResourceManager.h"
#include "SaveGame.h"
#include "CCPlayer.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CTlkTable.h"
#include "SoundManager.h"
#include "WorldDatabase.h"
#include "GameMode.h"
#include "GameModeLoading.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include <xmmintrin.h>

#include "ResRef.h"  // verified class header (tools/adopt.py)
extern "C" unsigned long __stdcall GetTickCount();

namespace ECBase { class ECString : public std::wstring { public: ECString() {} ECString(const std::wstring& s):std::wstring(s) {} using std::wstring::operator=; ECString* Assign(const wchar_t*); }; template<class T> class ECDynArray { public: unsigned GetCount(); }; }


namespace Math { struct Vector4f { union { struct {float x,y,z,w;}; __m128 value; }; Vector4f() { x=0.0; y=0.0; z=0.0; } __forceinline Vector4f& operator=(const Vector4f& v) { value=v.value; return *this; } }; }
class OnlineFeatures { public: void SendOnlineTelemetry(int,int,const std::wstring*,int); };
class GameClock { public: virtual void vf0(); virtual void vf4(); virtual float GetDelta(); };
EclipseGame* FUN_00402CA0();
namespace EngineServices {
int Get();
void* GetLog();
}
namespace ECLog {
void Log(void*,const wchar_t*,int,unsigned short,const wchar_t*,...);
}
namespace Stub { bool ReturnFalse(); }
class WorldTimer { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void Load(Gff4::BlockRef*); };

class RIMTree;
extern CClientExoApp* g_clientExoApp;
extern Eclipse::IGraphicsInternal* g_graphics;
extern std::wstring g_emptyString;
extern CTlkTable* g_tlkTable;
extern const bool DAT_00AF1110, DAT_00AF1111;
#include "CGameEffect.h"

namespace EC { namespace Cutscene { char ReadAreaTagAndLodPosition(void*, std::wstring*, Math::Vector4f*); } }
// FUNCTION: 0x006C76F0
void GameModeLoading::UpdateGameLoad()
{
 GameModeLoadingState* s = state;
 CCModule* module = g_clientExoApp->GetModule();
 int result=s->failCode;
 if (result) { FailLoad(result); return; }
 switch (s->gameLoadStep) {
 case 0: return;
 case 1:
  if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(),L".\\GameModeLoading.cpp",0x27f,0x16,L"Loading - Start");
  ReleaseGraphicsCaches(); field138[4]=2; field138[8]=GetTickCount(); g_clientExoApp->SetPaused(true,false); saveFailed=0;
  FUN_00402CA0()->f1E8=1;
  if (EclipseGame::Get()) { ECBase::ECString name(state->GetModuleName()); EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME','MMOD',&name,0); if (loadKind==8) { ((ECBase::ECString&)name).Assign(L""); EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME','MPTR',&name,0); } }
  { CCPlayer* player=g_clientExoApp->player; if(player) player->ResetPlayTime(); }
  s->SetGameLoadStep(2); break;
 case 2: g_graphics->SetLoadingScreenRendering(true); s->SetGameLoadStep(3); break;
 case 3: g_clientExoApp->UnloadModule(); ReleaseGraphicsCaches(); if (!s->loadedFromSave) g_clientExoApp->DeleteSaveGame(); s->SetGameLoadStep(4); break;
 case 4: WorldDatabase::Get()->Reset(true); s->SetGameLoadStep(5); break;
 case 5: {
  if (s->loadedFromSave && !g_clientExoApp->saveGame->ParseData()) { FailLoad(0x21); break; }
  g_clientExoApp->ResetTimeScale();
  if (s->loadedFromSave) {
   Gff4::BlockRef root=g_clientExoApp->saveGame->GetRootStruct(); WorldDatabase::Get()->ReadFromSave(&root);
   Gff4::BlockRef game=g_clientExoApp->saveGame->GetGameStateStruct();
   if (game.block) { __declspec(align(16)) Gff4::BlockRef timer=game.GetStructField(0x413c); if(game.block) g_clientExoApp->worldTimer->Load(&timer);
    if (!game.IsFieldUnset(0x40f2)) CGameEffect::s_nextEffectId=game.GetRawDword(0x40f2,(unsigned*)&CGameEffect::s_nextEffectId);
    else CGameEffect::s_nextEffectId=1;
   }
  } else CGameEffect::s_nextEffectId=1;
  s->SetGameLoadStep(6); break;
 }
 case 6: { ModuleResourceManager* resources=g_clientExoApp->moduleResourceManager; resources->LoadModuleResources(state->GetModuleName(),0,true,true); g_clientExoApp->LoadModuleResources(state->GetModuleName()); SoundManager::Get()->SyncProjects(); s->SetGameLoadStep(7); break; }
 case 7: module=new CCModule(state->GetModuleName()); g_clientExoApp->moduleId=module->field4.Get(); module->OpenCampaignCif(state->GetModuleName()); s->SetGameLoadStep(8); break;
 case 8: {
  bool female=false;
  if (s->loadedFromSave && g_clientExoApp && g_clientExoApp->saveGame) {
   Gff4::BlockRef pc=g_clientExoApp->saveGame->GetPlayerCharCharStruct();
   if(pc.block) { Gff4::BlockRef appearance=pc.GetStructField(0x3fc0); if(appearance.block) { unsigned char def=1; if(appearance.GetUInt8(0x3fc2,&def)==2) female=true; } }
  }
  if(female) g_tlkTable->SetGender(DAT_00AF1111); else g_tlkTable->SetGender(DAT_00AF1110);
  int result=module->Load(); if(result) FailLoad(result); else s->SetGameLoadStep(9); break;
 }
 case 9: {
  field149=0;
  if (!s->IsLoadedFromSave()) {
   if(FUN_00402CA0()->str144.size) {
    std::wstring tag; Math::Vector4f position;
    EclipseGame* game=FUN_00402CA0();
    if(EC::Cutscene::ReadAreaTagAndLodPosition(&game->str144,&tag,&position)) {
     Gff4::StructReader row=module->GetAreaRowByTag(tag);
     std::wstring res=row.ReadWStringById(0xcdd,std::wstring());
     if(res.size) { ArrivalPoint point(module->arrivalPoint); point.SetFromWString(res); point.areaTag=tag; point.position=position; point.waypointTag=g_emptyString; module->arrivalPoint=point; }
    }
    field149=1;
   }
   if(FUN_00402CA0()->str17C.size) {
    std::wstring tag(FUN_00402CA0()->str17C);
    __declspec(align(16)) Gff4::StructReader row=module->GetAreaRowByTag(tag);
    std::wstring res=row.ReadWStringById(0xcdd,std::wstring());
    if(res.size) { ArrivalPoint point(module->arrivalPoint); point.SetFromWString(res); point.areaTag=tag; point.waypointTag=g_emptyString; module->arrivalPoint=point; }
    field149=1;
   }
  }
  arrivalPoint=module->arrivalPoint; s->SetGameLoadStep(10); break;
 }
 case 10: { unsigned id=-1; if(s->loadedFromSave) { __declspec(align(16)) Gff4::BlockRef party=g_clientExoApp->saveGame->GetPartyListStruct(); unsigned def=0; id=party.GetRawDword(0x17,&def); } g_clientExoApp->player->CreateParty(id); s->SetGameLoadStep(11); break; }
 case 11: if (!g_clientExoApp->player->LoadFromSavegame(0)) FailLoad(0x23); else s->SetGameLoadStep(12); break;
 case 12: if (!s->loadedFromSave) g_clientExoApp->NewSaveGame(); if (!field149 && !s->loadedFromSave) { interruptible=true; g_clientExoApp->aiMaster->Update(0); } s->SetGameLoadStep(13); break;
 case 13: {
  interruptible=false; if (screen==0x21) SetScreen(14);
  __declspec(align(16)) Gff4::StructReader row=module->GetAreaRowByTag(arrivalPoint.areaTag);
  if(row.dataPtr) {
   { std::wstring res=row.ReadWStringById(0xcdd,std::wstring());
    if(arrivalPoint.NotEqualsWString(res)) { arrivalPoint.SetFromWString(res); CCModule* loadedModule=g_clientExoApp->GetModule(); loadedModule->arrivalPoint=arrivalPoint; }
   }
   g_clientExoApp->GetModule()->CreateAreaList(&arrivalPoint);
   CSAreaList* areas=g_clientExoApp->GetModule()->areaList;
   if(!areas->ReadAreas(1)) g_clientExoApp->GetModule()->DropAreaList();
   else { s->SetGameLoadStep(14); break; }
  }
  FailLoad(0x12); break;
 }
 case 14: { ModuleResourceManager* m=g_clientExoApp->moduleResourceManager; if(m->rootTree) { m->SetCurrentTree(arrivalPoint.areaTag); s->SetGameLoadStep(15); } else goto resetStep; break; }
 case 15: { ModuleResourceManager* m=g_clientExoApp->moduleResourceManager; if(m->rootTree) { float dt=FUN_00402CA0()->GetClock()->GetDelta(); if(m->Update(dt)==true) s->SetGameLoadStep(16); } else goto resetStep; break; }
 resetStep: s->SetGameLoadStep(0); break;
 case 16: if (s->loadedFromSave) g_clientExoApp->GetParty()->Load(); s->SetGameLoadStep(17); break;
 case 17: { int result=module->LoadAreas(); if (result==1) { ReleaseGraphicsCaches(); s->SetGameLoadStep(18); } else if (result) FailLoad(result); break; }
 case 18: if(s->loadedFromSave) { Gff4::BlockRef game=g_clientExoApp->saveGame->GetGameStateStruct(); if(game.block) { Gff4::BlockRef ai=game.GetStructField(0x40fc); g_clientExoApp->aiMaster->Load(&ai); } } s->SetGameLoadStep(19); break;
 case 19: SwitchToArrivalArea(); s->SetGameLoadStep(20); break;
 case 20: if (!IsAnyObjectLoading()) { result=module->OnGameLoaded(); if (result) { FailLoad(result); return; } else s->SetGameLoadStep(21); } break;
 case 21: PlaceParty(); g_clientExoApp->GetParty()->RestoreSelection(); s->SetGameLoadStep(22); break;
 case 22: { CSAreaList* list=g_clientExoApp->GetModule()->areaList; int count=list->{vfptr}.GetCount(); for (int i=0;i<count;++i) { CCArea* area=list->GetAreaByIndex(i); if (area) area->loadedFromSave=0; } s->SetGameLoadStep(23); break; }
 case 23: { CSAreaList* list=g_clientExoApp->GetModule()->areaList; list->GetAreaById(g_clientExoApp->player->GetControlledCreatureAreaId()); arrivalPoint.areaTag.Assign(L""); s->SetAreaStep(1); SetLoadKind(6); g_graphics->SetLoadingScreenRendering(false); g_clientExoApp->guiSystem->NoOp_24(); ReleaseGraphicsCaches(); g_clientExoApp->SetPaused(false,false); if(!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\GameModeLoading.cpp",0x492,0x16,L"Loading - End"); break; }
 }
}

