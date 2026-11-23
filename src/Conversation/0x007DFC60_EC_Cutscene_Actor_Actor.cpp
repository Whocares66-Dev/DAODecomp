#include <intrin.h>
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// ECString uses the VC8 library while ClipRecord exposes the out-of-line string constructors.
#define wstring VC8WString
#include "ECBase/ECString.h"
#undef wstring
#include "Quaternion.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
// Each nested-class header publishes a different partial view of its owner.
#define Actor ClipRecordTypes
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef Actor
namespace Math {
struct PositionVector : Vector4f {
 PositionVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
}
namespace Gff4 { class Block; struct GenericRef { Block* block; unsigned offset; int unk8; unsigned unkC; unsigned* GetStructReader(unsigned*); }; }
namespace Multithreading { template<class T> struct SynchSafePointer { int p[2]; SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); }; }
class CAppearance { public: int p[0x1f0/4]; CAppearance(); ~CAppearance(); }; class SoundEmitter { public: int p[0x60/4]; SoundEmitter(); ~SoundEmitter(); };
namespace Graphics { class IBaseObject; } class LookAt; class AnimBase;
namespace EC { namespace Cutscene {
class BindRecord;
class CutscenePlayer { public: int pad[0x15c/4]; std::wstring blendtreeName; };
class ActorMember168 { public: int p[0x4c/4]; ActorMember168(Multithreading::SynchSafePointer<int>); ~ActorMember168(); };
class Actor { public:
 class Action; typedef ClipRecordTypes::ClipRecord ClipRecord; class BlendGadRecord {};
 Actor(Gff4::StructReader*,CutscenePlayer*); void AddAction(Gff4::StructReader*);
 std::wstring name; int actorId,room; bool master; char pad25[3]; std::wstring modelResRef,mappingTag; bool mappingRequired; char pad61[15]; Math::PositionVector travelSlope; int cameraTarget; Actor* cameraTargetActor; int pad88[2]; Math::PositionVector basePosition; Quaternion baseOrientation; Math::PositionVector position; Quaternion orientation; Math::PositionVector stepStartPosition; Math::PositionVector originPos; Quaternion originOri; Math::PositionVector finalPos; Quaternion finalOri; int pad120[4]; Math::PositionVector clipTravelPosition; Quaternion clipTravelOrientation; CutscenePlayer* player; Graphics::IBaseObject* model; LookAt* lookAt; bool hasHeadtrackingAction,headtrackingCacheValid,realignWanted,realignSkipsToleranceTest,realigned,realignForced,movedThisStep; char pad163; float unk164; ActorMember168 member168; int playAnimationCount; bool bound,modelNotOwned; char pad1ba[2]; int boundPlaceableId,mappedCreatureId; std::wstring creatureResRef; AnimBase* assembledEntity; int pad1e4[3]; CAppearance appearance; unsigned short appearanceType; char pad3e2[14]; SoundEmitter soundEmitter; bool usesPose,poseHumanoid; char pad452[2]; int pose,previousPose; std::wstring treeName,poseClip,previousPoseClip,transitionClip; float poseTimeIn,transitionLength,poseSpeed,transitionDelay; bool posePlaying,transitionPlaying,previousPosePlaying,followerRuleApplied,followerEntryFound; char pad4e1[3]; float animationWeightSum; int lod,ambientAnimPattern; unsigned char inventoryMask; char pad4f1[3]; BindRecord* bindRecord; std::vector<unsigned> crustActorIds; int crustTarget; bool crustApplied; char pad50d[3]; float modelScale; int lightSubsetCell; std::vector<Action*> actions; std::vector<ClipRecord> clipRecords; std::vector<BlendGadRecord> blendList,extendedList;
}; }}
template<> std::vector<unsigned>::vector(std::vector<unsigned>::size_type);
template<> void std::vector<unsigned>::_Tidy() throw();
template<> std::vector<EC::Cutscene::Actor::Action*>::vector(std::vector<EC::Cutscene::Actor::Action*>::size_type);
template<> void std::vector<EC::Cutscene::Actor::Action*>::_Tidy() throw();
template<> std::vector<EC::Cutscene::Actor::ClipRecord>::vector(std::vector<EC::Cutscene::Actor::ClipRecord>::size_type);
template<> void std::vector<EC::Cutscene::Actor::ClipRecord>::_Tidy() throw();
template<> std::vector<EC::Cutscene::Actor::BlendGadRecord>::vector(std::vector<EC::Cutscene::Actor::BlendGadRecord>::size_type);
template<> void std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Tidy() throw();

// FUNCTION: 0x007DFC60
EC::Cutscene::Actor::Actor(Gff4::StructReader* r,CutscenePlayer* p) : actorId(-1),room(-1),cameraTarget(-1),cameraTargetActor(0),baseOrientation(0,0,0,1),orientation(0,0,0,1),originOri(0,0,0,1),finalOri(0,0,0,1),clipTravelOrientation(0,0,0,1),player(p),model(0),member168(Multithreading::SynchSafePointer<int>(0)),playAnimationCount(0),bound(false),modelNotOwned(false),boundPlaceableId(-1),mappedCreatureId(-1),assembledEntity(0),appearanceType(0xffff),treeName(player->blendtreeName),poseTimeIn(0.0),transitionLength(0.0),posePlaying(false),transitionPlaying(false),previousPosePlaying(false),followerRuleApplied(false),followerEntryFound(false),bindRecord(0),crustActorIds(0),crustApplied(false),modelScale(1.0),lightSubsetCell(-2),actions(0),clipRecords(0),blendList(0),extendedList(0)
{
 struct ReaderLocals { union { float qdef[4]; int view2[4]; int list[3]; }; union { float def[3]; Gff4::GenericRef ref; }; union { int view[4]; __declspec(align(16)) float out[4]; }; } locals;
 Gff4::StructReader& action = *reinterpret_cast<Gff4::StructReader*>(locals.view);
 { union { const wchar_t* s; unsigned d; float f; unsigned i; }; unsigned char b; s=L""; void* field;
  field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(2);((ECBase::ECString*)&name)->Assign((const wchar_t*)r->ReadStringPtr(field,&s));
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1451); actorId=r->ReadDword((unsigned*)field,&d);
 b=0; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1467); master=r->ReadByte(field,&b)!=0;
 s=L""; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1452); ((ECBase::ECString*)&modelResRef)->Assign((const wchar_t*)r->ReadStringPtr(field,&s));
 s=L""; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1458); ((ECBase::ECString*)&creatureResRef)->Assign((const wchar_t*)r->ReadStringPtr(field,&s));
 s=L""; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1460); ((ECBase::ECString*)&mappingTag)->Assign((const wchar_t*)r->ReadStringPtr(field,&s));
 b=0; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1464); mappingRequired=r->ReadByte(field,&b)!=0;
 locals.def[0]=0.0; locals.def[1]=0.0; locals.def[2]=0.0;
 r->ReadFloatVector3(locals.out,reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view2))->FindFieldById(0x145e),locals.def); *(__m128*)&originPos=*(__m128*)locals.out;
 locals.qdef[0]=0.0; locals.qdef[1]=0.0; locals.qdef[2]=0.0; locals.qdef[3]=1.0; float* __restrict q=(float*)r->ReadFloatVector4ById(locals.out,0x145f,locals.qdef); originOri.x=q[0]; originOri.y=q[1]; originOri.z=q[2]; originOri.w=q[3];
 locals.def[0]=0.0; locals.def[1]=0.0; locals.def[2]=0.0; r->ReadFloatVector3(locals.out,reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view2))->FindFieldById(0x1465),locals.def); *(__m128*)&finalPos=*(__m128*)locals.out;
 locals.qdef[0]=0.0; locals.qdef[1]=0.0; locals.qdef[2]=0.0; locals.qdef[3]=1.0; q=(float*)r->ReadFloatVector4ById(locals.out,0x1466,locals.qdef); finalOri.x=q[0]; finalOri.y=q[1]; finalOri.z=q[2]; finalOri.w=q[3];
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1459); cameraTarget=r->ReadDword((unsigned*)field,&d);
 b=255; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1461); inventoryMask=r->ReadByte(field,&b);
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x145b); pose=r->ReadDword((unsigned*)field,&d);
 f=1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x145c); poseSpeed=r->ReadFloat(field,&f);
 b=1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x145d); poseHumanoid=r->ReadByte(field,&b)!=0;
 f=0; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1462); transitionDelay=r->ReadFloat(field,&f);
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1463); previousPose=r->ReadDword((unsigned*)field,&d);
 usesPose=pose!=-1; ECBase::ECString::Format(&poseClip,(unsigned short*)L"pose_%d",pose);
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1469); ambientAnimPattern=r->ReadDword((unsigned*)field,&d);
 d=-1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1608); crustTarget=r->ReadDword((unsigned*)field,&d);
 d=0; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x1468); lod=r->ReadDword((unsigned*)field,&d);
 f=1; field=reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(locals.view))->FindFieldById(0x146a); modelScale=r->ReadFloat(field,&f);

 r->GetListPtrById(locals.list,0x1456); lookAt=0; hasHeadtrackingAction=false; headtrackingCacheValid=false; realignWanted=false; realignSkipsToleranceTest=false; realigned=false; realignForced=false; movedThisStep=false; unk164=0.0f;
 i=0; unsigned char* __restrict entry=(unsigned char*)(locals.list[0]+4); for(;i < (locals.list[0] ? *(unsigned*)locals.list[0] : 0);++i,entry+=8) { unsigned offset=*(volatile unsigned*)(entry+4); locals.ref.block=(Gff4::Block*)locals.list[1]; locals.ref.offset=locals.list[2]; locals.ref.unk8=offset; locals.ref.unkC=*(unsigned short*)entry; locals.ref.GetStructReader((unsigned*)&action); if(action.dataPtr) AddAction(&action); }
}



}
