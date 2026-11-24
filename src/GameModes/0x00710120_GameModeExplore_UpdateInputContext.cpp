#include "ECBase/ECString.h"
// best attempt, score 1552 (0 = match), GPT-6.1 Terra (Codex): Best score 1552, first difference +0xe; frame and local temporary placement differ throughout. Tried explicit locals, temporary strings and integer references, inlined wrapper, branch ordering and declaration variations. Temporaries reproduce the 0x1c0 frame with first difference +0x2d but produce score 1646; suspect original uses a mixture of statement temporaries and reused locals. One experimental check had a compile error.
class InputModes { public: static void* Get(); void Activate(const int&, const ECBase::ECString&); };
namespace SmartData { class Attribute { public: int unk0; int Get(); }; }
class Stub { public: unsigned char GetByte_0xC(); };
class CCParty { public: int IsInParty(unsigned int); };
class CCObjectData { public:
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
virtual void vf70();
virtual void vf71();
virtual void vf72();
virtual void vf73();
virtual void vf74();
virtual void vf75();
virtual void vf76();
virtual void vf77();
virtual void vf78();
virtual void vf79();
virtual void vf80();
virtual void vf81();
virtual void vf82();
virtual void vf83();
virtual void vf84();
virtual void vf85();
virtual void vf86();
virtual void vf87();
virtual void vf88();
virtual void vf89();
virtual void vf90();
virtual void vf91();
virtual void vf92();
virtual void vf93();
virtual void vf94();
virtual void vf95();
virtual void vf96();
virtual void vf97();
virtual void vf98();
virtual void vf99();
virtual void vf100();
virtual void vf101();
virtual void vf102();
virtual void vf103();
virtual void vf104();
virtual void vf105();
virtual void vf106();
virtual void vf107();
virtual void vf108();
virtual void vf109();
virtual void vf110();
virtual void vf111();
virtual void vf112();
virtual void vf113();
virtual void vf114();
virtual void vf115();
virtual int vf1D0();
 char pad[0x4e4]; Stub unk4E8; };
class CCObject { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual CCObjectData* GetData();
 SmartData::Attribute unk4; char pad8[0xc]; unsigned char type; char pad15[0x417]; unsigned char interactive; };
class IGUISystem { public:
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
virtual void vf70();
virtual bool IsCursorOverGUI(); };
class CameraControllerBase { public: int pad[4]; int lookLatched; };
class GameModeController { public: char pad[0x60]; CameraControllerBase* cameraController; };
class CClientExoApp { public: char pad[0x114]; GameModeController* gameModeController; char pad118[0x40]; IGUISystem* guiSystem; CCObject* GetObjectById(unsigned); CCObject* GetControlledCreature(); CCParty* GetParty(); };
extern CClientExoApp* g_clientExoApp;
class AimRecord;
class GameModeExplore { public:
 char pad[0xcc]; unsigned cursorObject; AimRecord* cursorHit; bool groundWalkable;
 static bool s_movePressed, s_dragSelecting; static SmartData::Attribute g_abilityTargeting;
 int GetAimTargetType(); bool AimRecordValid(AimRecord*, unsigned char); bool ValidTarget(void*, int); void UpdateInputContext();
};
// The mode name is the caller's temporary, built before the input modes are fetched.
static __forceinline void ActivateMode(const ECBase::ECString& name) { ((InputModes*)InputModes::Get())->Activate(2, name); }
#define ACTIVATE_LOCAL(text) { ActivateMode(L##text); }
#define ACTIVATE_TEMP(text) { ((InputModes*)InputModes::Get())->Activate(2, L##text); }
// FUNCTION: 0x00710120
void GameModeExplore::UpdateInputContext() {
 CClientExoApp* app = g_clientExoApp;
 GameModeController* modes = app->gameModeController;
 CameraControllerBase* camera = modes->cameraController;
 if (camera->lookLatched == 1) { s_movePressed = false; ACTIVATE_LOCAL("CursorLookMode"); return; }
 if (s_dragSelecting) { s_movePressed = false; ACTIVATE_LOCAL("DragSelectMode"); return; }
 if (g_abilityTargeting.Get()) s_movePressed = false;
 unsigned id = cursorObject;
 CCObject* object = app->GetObjectById(id);
 IGUISystem* gui = g_clientExoApp->guiSystem;
 AimRecord* record = cursorHit;
 if (gui->IsCursorOverGUI() && !object) {
   if (g_abilityTargeting.Get()) ACTIVATE_LOCAL("TargetingModeOverGUI") else ACTIVATE_LOCAL("CursorOverGUI")
 } else if (g_abilityTargeting.Get()) {
   if (AimRecordValid(record, ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType()) || ValidTarget(object, ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType())) ACTIVATE_LOCAL("TargetingModeOverValidTarget") else ACTIVATE_LOCAL("TargetingModeOverInvalidTarget")
 } else if (object) {
   switch(object->type) {
   case 6:
     if (object == g_clientExoApp->GetControlledCreature()) {
       if (!g_clientExoApp->guiSystem->IsCursorOverGUI()) ACTIVATE_LOCAL("CursorOverPartyMember") else ACTIVATE_TEMP("CursorOverPortrait")
     } else if (object->GetData()->vf1D0()) ACTIVATE_TEMP("CursorOverUsableObject")
     else if (g_clientExoApp->GetParty()->IsInParty(object->unk4.Get()) == 1) {
       if (!g_clientExoApp->guiSystem->IsCursorOverGUI()) ACTIVATE_TEMP("CursorOverPartyMember") else ACTIVATE_TEMP("CursorOverPortrait")
     } else {
       CCObjectData* data = object->GetData();
       if (!data->unk4E8.GetByte_0xC()) ACTIVATE_TEMP("CursorOverFriendlyNPC")
       else { CCObjectData* data2 = object->GetData();
         if (data2->unk4E8.GetByte_0xC()) ACTIVATE_TEMP("CursorOverHostileNPC") else ACTIVATE_TEMP("CursorOverNull")
       }
     }
     break;
   case 7: ACTIVATE_TEMP("CursorOverNull"); break;
   case 10: if (object->interactive) ACTIVATE_TEMP("CursorOverUsableObject") else ACTIVATE_TEMP("CursorOverNull") break;
   case 8: ACTIVATE_TEMP("CursorOverNull"); break;
   default: ACTIVATE_TEMP("CursorOverNull"); break;
   }
 } else if (groundWalkable && cursorHit) ACTIVATE_TEMP("CursorOverStaticGeometry") else ACTIVATE_TEMP("CursorOverNull")
 if (!groundWalkable || !cursorHit) s_movePressed = false;
}


