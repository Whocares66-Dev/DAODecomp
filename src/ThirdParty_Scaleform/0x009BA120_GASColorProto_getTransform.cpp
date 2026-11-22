#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"
#include <new>
struct Q;
struct QTable { void (__thiscall *addref)(Q*); void (__fastcall *release)(Q*, int); };
struct Transform { float v[8]; };
struct Q { int unk0, unk4; QTable* table; char padC[0x1c]; Transform transform; };
struct RefHolder { int* block; Q* obj; __declspec(noalias) Q** FUN_00980F50(Q**); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad1C[5]; GASObject(int) throw(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*,char*,GASValue*); virtual void vf15(); };
class GASColorObject : public GASObject {};
#pragma pack(push,4)
struct Value { unsigned char type; unsigned char p1,p2,p3; double number; int extra; void FUN_00983360(); void FUN_00984200(GASObject*); };
#pragma pack(pop)
struct FUN_00982E40 { void Run(int,int,int); };
struct Args { int unk0; Value* result; GASObjectInterface* object; int padC[3]; char* env; bool FUN_00982E20(int); };
struct Object { bool FUN_00920270(void*, const char*, Value*); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GASColorProto { public: static void getTransform(Args*); };
// FUNCTION: 0x009BA120
void GASColorProto::getTransform(Args* args) {
 if (!args->FUN_00982E20(0x15)) { ((FUN_00982E40*)args)->Run((int)"Color",0,0); return; }
 GASColorObject* obj = static_cast<GASColorObject*>(args->object);
 if (obj) {
  Q* volatile temp; ((RefHolder*)((char*)obj + 0x30))->FUN_00980F50((Q**)&temp); Q* q = temp;
  if (q) {
   q->table->addref(q); q->table->release(q,0);
   Transform t = q->transform;
   void* mem = GMemory::Alloc(0x30); GASObject* result;
   if (mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a; result = new(mem) GASObject(0); } else result=0;
   void* env = args->env+0x78; Object* target = (Object*)((char*)result+0x10);
   { Value v; v.type=3; v.number=(float)(t.v[4]*100.0); target->FUN_00920270(env,"ba",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=(float)(t.v[2]*100.0); target->FUN_00920270(env,"ga",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=(float)(t.v[0]*100.0); target->FUN_00920270(env,"ra",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=(float)(t.v[6]*100.0); target->FUN_00920270(env,"aa",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=t.v[5]; target->FUN_00920270(env,"bb",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=t.v[3]; target->FUN_00920270(env,"gb",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=t.v[1]; target->FUN_00920270(env,"rb",&v); if(v.type>=5) v.FUN_00983360(); }
   { Value v; v.type=3; v.number=t.v[7]; target->FUN_00920270(env,"ab",&v); if(v.type>=5) v.FUN_00983360(); }
   args->result->FUN_00984200(result);
   if(result) ((Q*)result)->table->release((Q*)result,0);
   Q* last = temp; last->table->release(last,0);
  }
 }
}




