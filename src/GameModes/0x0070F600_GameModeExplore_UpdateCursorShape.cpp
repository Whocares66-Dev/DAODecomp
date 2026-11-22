#include "CRules.h"
namespace std { class wstring { public: wchar_t data[14]; wstring(); wstring(const wchar_t*); ~wstring(); }; }
namespace ECBase { class ECString : public std::wstring { public: ECString() : std::wstring() {} ECString(const wchar_t* s) : std::wstring(s) {} }; }
class Input { public: static Input* Get(); bool IsDown(const int&); };
class CameraControllerExplore { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual bool IsTacticalCamera_44(); virtual bool IsPanDragging(); };
class IGUISystem { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void NoOp_4_110(const ECBase::ECString&); virtual void vf69(); virtual void vf70(); virtual bool ReturnFalse_11C(); };
class GameModeController { public: char pad0[0x60]; CameraControllerExplore* cameraController; };
class CCCreature;
class GameObject { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual CCCreature* vf4(); };
class CCCreature { public: int pad0[0x7f0/4]; int unk7F0; void SetLookAtTarget(int,int); };
class CClientExoApp { public: char pad0[0x114]; GameModeController* gameModeController; char pad118[0x40]; IGUISystem* guiSystem; GameObject* GetObjectById(unsigned); __forceinline GameModeController* GetGameModeController() { return gameModeController; } };
extern CClientExoApp* g_clientExoApp;
CCCreature* GetControlledCreature(); unsigned RandomBelow(unsigned);
namespace SmartData { class Attribute { public: int Get(); }; }
class AimRecord;
class GameModeExplore { public:
 char pad0[0x9c]; unsigned cursorLookTarget; char padA0[0x10]; int cursorLookDelay; char padB4[0x18]; unsigned cursorObject; AimRecord* cursorHit; bool groundWalkable;
 static SmartData::Attribute g_abilityTargeting; static int g_abilityTargetShape; static bool s_movePressed;
 void ClearCursorLookTarget(); int GetAimTargetType(); bool AimRecordValid(AimRecord*,unsigned char); bool AimObjectValid(unsigned,unsigned); static void GetObjectCursorName(GameObject* volatile,ECBase::ECString*); void UpdateCursorShape(float);
};
// FUNCTION: 0x0070F600
void GameModeExplore::UpdateCursorShape(float dt) {
 if (Input::Get()->IsDown(0x10) && g_clientExoApp->GetGameModeController()->cameraController->IsTacticalCamera_44()) {
   if (g_clientExoApp->GetGameModeController()->cameraController->IsPanDragging()) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"panning")); }
   else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"panning1")); }
   return;
 }
 unsigned obj=cursorObject;
 if (g_clientExoApp->guiSystem->ReturnFalse_11C() && obj==0xffffffff) {
   ClearCursorLookTarget();
   if (g_abilityTargeting.Get()) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"standard_targeting")); }
   else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"")); }
   return;
 }
 AimRecord* record=cursorHit;
 if (Input::Get()->IsDown(0x4b)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"standard_pressed")); return; }
 if (g_abilityTargeting.Get()) {
   if (AimRecordValid(record,(unsigned char)((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType())) {
     switch (g_abilityTargetShape) {
       case 0:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature")); } }
         break;
       case 1:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_circle_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_circle")); } }
         break;
       case 2:
         if (obj==0xffffffff) { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_cone_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_cone")); } }
         else { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature")); } }
         break;
     }
   } else if (AimObjectValid(obj,((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType())) {
     switch (g_abilityTargetShape) {
       case 0:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock")); } }
         break;
       case 1:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock")); } }
         break;
       case 2:
         if (obj==0xffffffff) { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock")); } }
         else { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creatureLock")); } }
         break;
     }
   } else {
     switch (g_abilityTargetShape) {
       case 0:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature_invalid_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature_invalid")); } }
         break;
       case 1:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_circle_invalid_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_circle_invalid")); } }
         break;
       case 2:
         { if (Input::Get()->IsDown(0x4a)) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_cone_invalid_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_cone_invalid")); } }
         break;
     }
   }
 } else if (obj!=0xffffffff) {
   GameObject* object=(GameObject*)g_clientExoApp->GetObjectById(obj);
   if (!object) return;
   if (obj==cursorLookTarget) {
     if (cursorLookDelay>0) { int elapsed=(int)(dt*1000.0); cursorLookDelay=(cursorLookDelay-elapsed<0) ? 0 : cursorLookDelay-elapsed; }
     else if (!cursorLookDelay) { CCCreature* creature=(CCCreature*)GetControlledCreature(); if (creature) creature->SetLookAtTarget(cursorLookTarget,2); cursorLookDelay=-1; }
   } else {
     cursorLookTarget=obj; CCCreature* creature=object->vf4();
     if (creature && creature->unk7F0) ClearCursorLookTarget();
     else { unsigned max=(unsigned)CRules::GetGlobalFloat(8,0x3fc13de1,0.0f); unsigned delay=RandomBelow(max-(unsigned)CRules::GetGlobalFloat(7,0x3fc13de1,0.0f)); delay+=(unsigned)CRules::GetGlobalFloat(7,0x3fc13de1,0.0f); cursorLookDelay=delay; }
   }
   ECBase::ECString text; GetObjectCursorName(object,&text); g_clientExoApp->guiSystem->NoOp_4_110(text);
 } else {
   if (groundWalkable && cursorHit) {
     ClearCursorLookTarget();
     if (s_movePressed) { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"standard_pressed")); } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"standard")); }
   } else {
     ClearCursorLookTarget();
     if (g_abilityTargeting.Get()) {
       switch (g_abilityTargetShape) {
         case 0: g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_creature_invalid")); break;
         case 1: g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_circle_invalid")); break;
         case 2: g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"target_cone_invalid")); break;
       }
     } else { g_clientExoApp->guiSystem->NoOp_4_110(ECBase::ECString(L"invalid_move")); }
   }
 }
}
