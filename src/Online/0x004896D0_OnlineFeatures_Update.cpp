// Supply the out-of-line members used by this caller alongside the shared layout.
#include <windows.h>
#define hdr hdr; wstring(const wstring&)
#define unk0() unk0(); unsigned GetCount(); T* At(unsigned); void RemoveAt(unsigned); static T s_default
#include "HttpManager.h"
#undef unk0
#undef hdr
#define LOCSTRING_GETTEXT_REF
#include <LocString.h>
void FUN_0042EBD0();
extern "C" void _invalid_parameter_noinfo();
namespace ECBase {
struct Achievement { char pad[0x48]; ECBase::ECString name; char pad2[0xf0-0x64]; ECBase::ECString desc; };
struct AddInRecord { char pad[0x15e]; bool unk15E; char pad2[0xd]; bool unk16C; };
template<> __forceinline int& ECDynArray<int>::operator[](unsigned i) {
 if (i < size()) return ElementAt(i);
 return s_default;
}
}
namespace Core { template<class T> class VectorOps { public: void VectorClear(bool); }; }
class ContentManager { public: void ClearDirtyFlags(); void ShowPendingPopup(); };
class LockerManager { public: void Update(); }; class OfferManager { public: void Update(); }; class DADM { public: char pad[0x1c]; int state; void Update(); };
struct HttpResponse { char pad[0x24]; };
static __forceinline unsigned ResponseCount(const std::vector<OnlineRec24>& records) {
 const HttpResponse* first = reinterpret_cast<const HttpResponse*>(records.first);
 return first ? static_cast<unsigned>(reinterpret_cast<const HttpResponse*>(records.last) - first) : 0;
}
class Stub { public: int unk0,unk4,unk8; float unkC; __declspec(noinline) float GetFloat_0xC(); };
// Register-clobber stand-in for the existing out-of-line getter, not a replacement
// implementation. Modeling eax/ecx/edx clobbers lets Update keep the GUI and
// its vtable in edi/ebx, as in the executable. Only Update is being matched.
float Stub::GetFloat_0xC() { return ((float*)(unk0 + unk4))[unk8]; } class CClientOptions { public: char pad[0x190]; Stub unk190; }; extern CClientOptions* g_ClientOptions;
namespace GUI { class DragonAgeGUISystem { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual void vf42();
virtual void vf43();
virtual void vf44();
virtual void vf45();
virtual void vf46();
virtual void vf47();
virtual void vf48();
virtual void vf49();
virtual void vf50();
virtual void vf51();
virtual void vf52();
virtual void vf53();
virtual void vf54();
virtual void vf55();
virtual void vf56();
virtual void vf57();
virtual void vf58();
virtual void vf59();
virtual void vf60();
virtual void vf61();
virtual void vf62();
virtual void vf63();
virtual void vf64();
virtual void vf65();
virtual void vf66();
virtual void vf67();
virtual void vf68();
virtual void vf69();
virtual bool ShowAchievementUnlocked(const ECBase::ECString&, const ECBase::ECString&, const ECBase::ECString&, float); void ShowAndPushScene(unsigned int); }; }
class GameModeController { public: char pad[0x78]; int currentMode; }; class ModuleResourceManager { public: void UnloadModuleResources(); };
class CClientExoApp { public: char pad[0xc0]; ModuleResourceManager* moduleResourceManager; char pad2[0x114-0xc4]; GameModeController* gameModeController; char pad3[0x158-0x118]; GUI::DragonAgeGUISystem* guiSystem; void SendResumeGame(); }; extern CClientExoApp* g_clientExoApp;
class AddInsManager : public ECBase::ECDynArray<ECBase::AddInRecord> { public: void ApplyChanges(); };
class EclipseGame { public: static EclipseGame* Get(); AddInsManager* GetAddInManager(); };
class OnlineFeatures { public:
char pad0[0x61]; bool unk61; char pad62[0xdc-0x62]; bool unkDC; char padDD; bool unkDE; char padDF[5]; unsigned char unkE4; char padE5[8]; bool unkED; char padEE[0x11c-0xee];
ECBase::ECDynArray<int> unk11C; char pad12c[0x6b80-0x12c]; ECBase::ECDynArray<int> unk6B80; char pad6b90[0x6c90-0x6b90]; Core::VectorOps<unsigned int> unk6C90; char pad6c91[0x6d18-0x6c91]; LockerManager* lockerManager; OfferManager* offerMgr; ContentManager* contentManager; ContentManager* contentManager2; HttpManager* httpManager; DADM dadm; char pad6d4c[0x6ef0-0x6d4c]; ECBase::ECDynArray<ECBase::Achievement> achievements;
void Update(); void ProcessHttpResponses(); void BeginConnect(); void SetPrcRebootFlag(unsigned char); bool CanShowOnlineScreen(int);
};
#pragma strict_gs_check(on)
// FUNCTION: 0x004896D0
void OnlineFeatures::Update() {
 FUN_0042EBD0();
 if (contentManager) contentManager->ClearDirtyFlags();
 if (unkDE && lockerManager) lockerManager->Update();
 if (offerMgr) offerMgr->Update();
 if (contentManager) contentManager->ShowPendingPopup();
 DADM* d = &dadm; if (d->state != 0 && d->state != 1) d->Update();
 if (httpManager) { httpManager->Update(); if ((int)ResponseCount(httpManager->records) > 0) ProcessHttpResponses(); }
 if (unk11C.size() && CanShowOnlineScreen(unk11C[0]) && g_clientExoApp) { GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem; if (gui) { gui->ShowAndPushScene(*unk11C.At(0)); ((ECBase::ECDynArray<unsigned int>*)&unk11C)->RemoveAt(0); } }
 if (unk6B80.size() && CanShowOnlineScreen(0x37) && g_clientExoApp && g_clientExoApp->guiSystem && *unk6B80.At(0)>=0 && *unk6B80.At(0)<(int)achievements.GetCount()) {
 ECBase::ECString title(LocString(0x5b89b).GetText());
 ECBase::ECString name(achievements.At(*unk6B80.At(0))->name);
 ECBase::ECString desc(achievements.At(*unk6B80.At(0))->desc);
 if (g_clientExoApp->guiSystem->ShowAchievementUnlocked(title,name,desc,g_ClientOptions->unk190.GetFloat_0xC())) ((ECBase::ECDynArray<unsigned int>*)&unk6B80)->RemoveAt(0);
 }
 if (!unkDC && unkE4==1) BeginConnect();
 if (g_clientExoApp) { GameModeController* mode = g_clientExoApp->gameModeController; if (mode && unk61 && mode->currentMode==8 && EclipseGame::Get()) {
 AddInsManager* mgr=EclipseGame::Get()->GetAddInManager();
 for (unsigned int i=0; i<mgr->GetCount(); ++i) if (mgr->At(i)->unk15E) mgr->At(i)->unk16C=true;
 unk6C90.VectorClear(false);
 ModuleResourceManager* resources = g_clientExoApp->moduleResourceManager; if (resources) resources->UnloadModuleResources();
 EclipseGame::Get()->GetAddInManager()->ApplyChanges(); unk61=false;
 if (unkED) { SetPrcRebootFlag(0); g_clientExoApp->SendResumeGame(); }
 }
}



}
