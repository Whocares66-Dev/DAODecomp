// The published headers carry independent partial dependency declarations.
#include <new>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef small
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include <string.h>
#define CDataArrays CommandDataArrays
#include "Command.h"
#undef CDataArrays
#define CDataArrays HolderDataArrays
#define CGameEffect HolderGameEffect
#define EffectsHolder SEffectsHolderBase
#define vector SEffectsVector
#include "SEffectsHolder.h"
#undef vector
#undef EffectsHolder
#undef CGameEffect
#undef CDataArrays
#define CGameEffect EffectsGameEffect
#define Stub EffectsStub
#define EffectList EffectsList
#define EffectMatcher EffectsMatcher
#define EffectMatcherVector EffectsMatcherVector
#define vector EffectsVector
#define Template EffectsTemplate
#include "EffectsHolder.h"
#undef Template
#undef vector
#undef EffectMatcherVector
#undef EffectMatcher
#undef EffectList
#undef Stub
#undef CGameEffect
#define Command PoolCommand
#define vector PoolVector
#include "CommandPool.h"
#undef vector
#undef Command
class CDataArrays { public: int pad[8]; CDataArrays(); void SetInteger(int,int); };
class CGameEffect : public CDataArrays { public: int unk20[2]; int durationType; int duration; int pad30[19]; CGameEffect(int); static void __cdecl SetCreatorFromObjectId(CGameEffect*,int); };
class CCommand;
class ClientAIMaster { public: int pad[27]; CommandPool* commandHandler; };
class Animation { public: virtual void vslot00(); int BlendLength(int,float); };
class CCObject : public Animation { public:
 virtual void vslot04();
 virtual void vslot08();
 virtual void vslot0C();
 virtual void vslot10();
 virtual void vslot14();
 virtual void vslot18();
 virtual void vslot1C();
 virtual void vslot20();
 virtual void vslot24();
 virtual void vslot28();
 virtual void vslot2C();
 virtual void vslot30();
 virtual void vslot34();
 virtual void vslot38();
 virtual void vslot3C();
 virtual void vslot40();
 virtual void vslot44();
 virtual void vslot48();
 virtual void vslot4C();
 virtual void vslot50();
 virtual void vslot54();
 virtual void vslot58();
 virtual void vslot5C();
 virtual void vslot60();
 virtual void vslot64();
 virtual void vslot68();
 virtual void vslot6C();
 virtual void vslot70();
 virtual void vslot74();
 virtual void vslot78();
 virtual void vslot7C();
 virtual void vslot80();
 virtual void vslot84();
 virtual void vslot88();
 virtual void vslot8C();
 virtual void vslot90();
 virtual void vslot94();
 virtual void vslot98();
 virtual void vslot9C();
 virtual void vslotA0();
 virtual void vslotA4();
 virtual void vslotA8();
 virtual void vslotAC();
 virtual void Play(int,float,float,unsigned char);
 virtual void vslotB4();
 virtual void vslotB8();
 virtual void vslotBC();
 virtual void vslotC0();
 virtual void vslotC4();
 virtual void vslotC8();
 virtual void vslotCC();
 virtual void vslotD0();
 virtual void vslotD4();
 virtual void vslotD8();
 virtual void vslotDC();
 virtual void vslotE0();
 virtual void vslotE4();
 virtual void vslotE8();
 virtual void vslotEC();
 virtual void vslotF0();
 virtual void vslotF4();
 virtual void vslotF8();
 virtual void vslotFC();
 virtual void vslot100();
 virtual void vslot104();
 virtual void vslot108();
 virtual void vslot10C();
 virtual void vslot110();
 virtual void vslot114();
 virtual void vslot118();
 virtual void vslot11C();
 virtual void vslot120();
 virtual void vslot124();
 virtual void vslot128();
 virtual void vslot12C();
 virtual void vslot130();
 virtual void vslot134();
 virtual void vslot138();
 virtual void vslot13C();
 virtual void SetActive(unsigned char);
 int pad04[27]; EffectsHolder effects; char pad78[0x420 - 0x78]; unsigned char unk420; unsigned char deactivationPending;
 int AnimationLength(int); int AddCommand(CCommand*,int,int); void SetObjectInteractive(unsigned char);
};
class CClientExoApp { public: int pad[107]; ClientAIMaster* aiMaster; CCObject* GetObjectById(unsigned); };
class CVirtualMachine { public: int StackPopObject(unsigned*); int StackPopInteger(int*); };
extern CVirtualMachine* g_VirtualMachine; extern CClientExoApp* g_clientExoApp;
class ClientScriptCommand { public: int SETOBJECTACTIVE(int,int); };
// FUNCTION: 0x006D67A0
int ClientScriptCommand::SETOBJECTACTIVE(int id, int nArgs) {
 unsigned objectId;
 if (!g_VirtualMachine->StackPopObject(&objectId)) return -0x27f;
 int active=0; if (nArgs>=2 && !g_VirtualMachine->StackPopInteger(&active)) return -0x27f;
 int animation=0; if (nArgs>=3 && !g_VirtualMachine->StackPopInteger(&animation)) return -0x27f;
 int effect=0; if (nArgs>=4 && !g_VirtualMachine->StackPopInteger(&effect)) return -0x27f;
 CCObject* object = g_clientExoApp->GetObjectById(objectId);
 if (object) {
  bool isActive = active != 0;
  EffectsHolder* holder = &object->effects;
  int priority = holder->GetTopEffectAnimationPriority();
  if (isActive) {
   object->SetActive(1);
   if (animation && priority<=0) {
    object->Play(animation,1.0f,-1.0f,1);
    ClientAIMaster* ai = g_clientExoApp->aiMaster;
    Command* command = reinterpret_cast<Command*>(ai->commandHandler->New());
    int length=object->AnimationLength(animation);
    int delay=length-object->BlendLength(length,-2.0f);
    CDataArrays* data=new CDataArrays;
    data->SetInteger(0,delay); command->SetType(13); command->data=reinterpret_cast<CommandDataArrays*>(data); command->isStatic=1;
    object->AddCommand((CCommand*)command,1,-1);
   }
  } else {
   if (animation && priority<=0) {
    ClientAIMaster* ai = g_clientExoApp->aiMaster;
    Command* command = reinterpret_cast<Command*>(ai->commandHandler->New());
    CDataArrays* data=new CDataArrays;
    data->SetInteger(0,animation); command->SetType(14); command->data=reinterpret_cast<CommandDataArrays*>(data); command->isStatic=1;
    object->AddCommand((CCommand*)command,1,-1);
    object->deactivationPending=1; object->SetObjectInteractive(0);
   } else object->SetActive(0);
  }
  if (effect && animation && priority<=0) {
   CGameEffect* e=new CGameEffect(4);
   if (e) {
    int length=0; int type;
    if (animation) { length=object->AnimationLength(animation); type=2; } else type=1;
    e->durationType=type; e->SetInteger(0,effect); e->duration=length;
    CGameEffect::SetCreatorFromObjectId(e,objectId); reinterpret_cast<SEffectsHolder*>(holder)->AddEffect(e);
   }
  }
 }
 return 0;
}
