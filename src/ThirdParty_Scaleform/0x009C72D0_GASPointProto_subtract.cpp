#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Context { char pad[0x78]; int unk78; };
struct Object;
struct GASValue { Object* FUN_00983120(Context*); void FUN_00984200(Object*); };
struct State { int pad0; GASValue* result; char* self; int padC[3]; Context* context; int count; char* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Holder { void Run(Context*, double*); };
void FUN_009C6A80(Context*, Object*, double*);
extern char DAT_00C3FC0C;
struct Dispatch { void* unk0; void (__fastcall *release)(void*, int); };
class GASPointObject { public:
 int unk0, unk4; Dispatch* unk8; int pad[9];
 static void* operator new(size_t n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GASPointObject(Context*) throw();
 void FUN_009C6770(int*, char*);
 void FUN_009C67D0(Context*, double*);
};
class GASPointProto { public: static void subtract(void*); };
// FUNCTION: 0x009C72D0
void GASPointProto::subtract(void* param) {
 State* s = (State*)param;
 GASPointObject* point = new GASPointObject(s->context);
 if (s->count > 0) {
  Object* obj = ((GASValue*)s->FUN_00983430(0))->FUN_00983120(s->context);
  if (obj) {
   if (!s->FUN_00982E20(16)) { ((FUN_00982E40*)s)->Run("Point",0,0); if (point) point->unk8->release(point,0); } else {
   Holder* h = s->self ? (Holder*)(s->self - 16) : 0;
   double a[2], b[2];
   h->Run(s->context,a);
   FUN_009C6A80(s->context,obj,b);
   a[0] = (-b[0]) + (a[0]); a[1] = (-b[1]) + (a[1]);
   point->FUN_009C67D0(s->context,a);
   goto set_result;
   }
   return;
  }
 }
 point->FUN_009C6770(&s->context->unk78,&DAT_00C3FC0C);
set_result:
 s->result->FUN_00984200((Object*)point);
 if (point) point->unk8->release(point,0);
}






