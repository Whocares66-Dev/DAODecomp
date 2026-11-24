#include <xmmintrin.h>
#include "CSubActionController.h"
// Isolate EffectsHolder's legacy container declaration from MovementPath's.
#define std EffectsHolderContainers
#include "EffectsHolder.h"
#undef std
#include "Math/Vector4f.h"
using Math::Vector4f;
// Supplement declarations absent from the shared headers, without replacing
// their class definitions or layouts.
#define DefineSaveStruct DefineSaveStruct(void* templateSet); \
 unsigned GetObject(unsigned); float GetFloat(unsigned); int GetInteger(unsigned); \
 Vector4f* GetVector(unsigned); void SetVector(unsigned,Vector4f*); \
 void SetInteger(unsigned,int); void SetFloat(unsigned,float); \
 static unsigned int __cdecl UnusedSaveStructDeclaration
#include "SubAction.h"
#undef DefineSaveStruct
#define CopyXYZ CopyXYZ(void* src); static float __cdecl LengthSquared2D(float*); void* UnusedCopyXYZDeclaration
#include "MovementPath.h"
#undef CopyXYZ
class CCArea;
class CCCreature;
class CCCreatureStats { public: void CheckModalAbilities(char,unsigned,char); };
namespace SmartData { class Attribute { public: CCCreatureStats* Get(); int unk0[4]; }; }
class CCPlaceable { public: char pad0[0x638]; unsigned char baseType; };
#pragma pack(push,4)
class CCObject {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual CCCreature* Creature();
 virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
 virtual CCPlaceable* Placeable();
 virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
 virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
 virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54();
 virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
 virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
 virtual void vf78(); virtual void vf7C(); virtual void vf80();
 virtual bool InMeleeReach(CCCreature*,Vector4f*);
 virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual void vf94();
 virtual bool MeleeRingSpot(CCCreatureStats*,Vector4f*,float,int,int);
 SmartData::Attribute attr;
 char pad14[0x120-0x14];
 // The embedded position is four-byte aligned in the object's packed ABI.
 struct PositionStorage {
  float coordinates[4];
  __forceinline Vector4f* operator&() { return reinterpret_cast<Vector4f*>(this); }
 } position;
 CCArea* Area();
};
struct TimerData { int unk0,unk4,elapsed; };
class CCCreature : public CCObject {
public:
 char pad130[0x2b8-0x130]; TimerData* unk2B8;
 char pad2BC[0x7c4-0x2bc]; SmartData::Attribute stats;
 char pad7D4[0xa30-0x7d4]; int movementController;
 char padA34[0xcec-0xa34]; int approachTimer; bool approachTimerActive;
 MovementPath* Movement(); int PathBlocker();
};
#pragma pack(pop)
class CClientExoApp { public: CCObject* GetObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class CSSubActionHandler : public CSubActionController { public:
 bool HasCreatureAndSubAction(CCCreature*,SubAction*);
 static bool __stdcall HasData(CDataArrays*,CCCreature*);
 bool ApproachTargetValid(CCObject*,CCCreature*,float,int);
 void SetWeaponState(CCCreature*,int,unsigned char);
 bool SetApproachGoal(CCCreature*,CDataArrays*,CCArea*);
 bool ApproachGoalMoved(CCCreature*,CDataArrays*,void*);
 bool ApproachTimedOut(CCCreature*,CDataArrays*);
 int MoveUpdate(CCCreature*,CDataArrays*,float,int);
 int ApproachMelee(SubAction*,CCObject*);
};
// FUNCTION: 0x007AA560
int CSSubActionHandler::ApproachMelee(SubAction* action, CCObject* owner) {
 static float s_pathShortcutBudgetSeconds=0.003f;
 CCCreature* creature=owner->Creature();
 if (!HasCreatureAndSubAction(creature,action)) return -3;
 CDataArrays* data=action->data;
 if (!HasData(data,creature)) return -3;
 unsigned id=data->GetObject(0);
 CCObject* target=g_clientExoApp->GetObjectById(id);
 if (!ApproachTargetValid(target,creature,0.0f,0)) return -7;
 CCArea* area=creature->Area();
 if (!area) return -3;
 float distance=data->GetFloat(3);
 bool isCreature=target->Creature()!=0;
 Vector4f spot(0.0f, 0.0f, 0.0f);
 if (isCreature) {
  CCCreatureStats* targetStats=creature->attr.Get();
  if (!target->MeleeRingSpot(targetStats,&spot,distance,1,0)) return -5;
  data->SetVector(0,&spot);
 } else data->SetVector(0,&target->position);
 if (!data->GetFlag(0)) {
  float seconds=data->GetFloat(5);
  if (seconds>0.0f) {
   int ms=(int)(seconds*1000.0);
   creature->approachTimer=ms;
   creature->approachTimerActive=ms>0;
  }
  if (isCreature) data->SetVector(3,&spot);
  else {
   data->SetVector(3,&target->position);
   CCCreatureStats* targetStats=creature->attr.Get();
  if (!target->MeleeRingSpot(targetStats,&spot,distance,1,0)) return -5;
   data->SetInteger(3,1500);
  }
  data->SetVector(1,&spot);
  if (target->InMeleeReach(creature,&spot)) return 1;
  int weaponState=data->GetInteger(2);
  SetWeaponState(creature,weaponState,1);
  creature->stats.Get()->CheckModalAbilities(1,0,0);
  data->SetVector(2,&creature->position);
  data->SetFloat(2,0.0f);
  SetApproachGoal(creature,data,area);
 } else {
  if (((EffectsHolder*)((char*)creature+0x70))->GetEffectsFlags()&1) return -8;
  bool refresh=false;
  if (!isCreature) {
   if (target->Placeable() && target->Placeable()->baseType!=1) {
    *(__m128*)&spot=*(__m128*)data->GetVector(1);
    if (target->InMeleeReach(creature,&spot)) return 1;
   }
   int timer=data->GetInteger(3)-creature->unk2B8->elapsed;
   if (timer<0) { refresh=true; timer=1500; }
   data->SetInteger(3,timer);
  }
  if (refresh || ApproachGoalMoved(creature,data,&creature->movementController)) {
   bool moved=true;
   if (!isCreature) {
    data->SetInteger(3,1500);
    Vector4f* old=data->GetVector(1);
    CCCreatureStats* targetStats=creature->attr.Get();
  if (!target->MeleeRingSpot(targetStats,&spot,distance,1,0)) return -5;
    struct __declspec(align(16)) Delta { float x,y,z,w; } delta;
    *(__m128*)&delta=_mm_sub_ps(*(__m128*)old,*(__m128*)&spot);
    moved=Vector3::LengthSquared2D(&delta.x)>0.01f;
   }
   if (moved) {
    data->SetVector(1,&spot);
    SetApproachGoal(creature,data,area);
    if (isCreature) {
     data->SetVector(3,data->GetVector(1));

     if (creature->Movement()->LookAheadApproach(&creature->position,&spot,s_pathShortcutBudgetSeconds)) data->SetFlag(3,0);
    } else data->SetVector(3,&target->position);
   }
  }
  if (ApproachTimedOut(creature,data)) return -10;
 }
 int result=MoveUpdate(creature,data,0.05f,7);
 if (result==-9 && creature->PathBlocker()==id && !isCreature) {
  CCCreatureStats* targetStats=creature->attr.Get();
  if (!target->MeleeRingSpot(targetStats,&spot,distance,1,1)) return -5;
  data->SetVector(1,&spot);
  SetApproachGoal(creature,data,area);
  data->SetInteger(3,1500);
  creature->Movement()->FinishDirectPath();
  return 0;
 }
 return result;
}




