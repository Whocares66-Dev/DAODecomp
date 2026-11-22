#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class Object;
class RefPtr { public: int* p; void Release(); __forceinline char* Get() const { return (char*)p+12; } };
typedef RefPtr RCPtr;
int** __fastcall FUN_0090F280(int**);
class GFxCharacter : public GRefCountBaseImpl { public:
virtual void vf4();
virtual void vf8();
virtual void vfC();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual int vf94();
virtual void vf98();
virtual void vf9C();
virtual void vfA0();
virtual void vfA4();
virtual void vfA8();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void vfCC();
virtual void vfD0();
virtual void vfD4();
virtual void vfD8();
virtual void vfDC();
virtual void vfE0();
virtual void vfE4();
virtual void vfE8();
virtual void vfEC();
virtual void vfF0();
virtual void vfF4();
virtual void vfF8();
virtual void vfFC();
virtual void vf100();
virtual void vf104();
virtual void vf108();
virtual void vf10C();
virtual void vf110();
virtual void vf114();
virtual void vf118();
virtual void vf11C();
virtual void vf120();
virtual void vf124();
virtual void vf128();
virtual void vf12C();
virtual void vf130();
virtual void vf134();
virtual void vf138();
virtual void vf13C();
virtual bool vf140();
void FUN_0097B3D0(RCPtr*); };

class Object { public:
virtual void vf0();
virtual void vf4();
virtual void vf8();
virtual void vfC();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual bool vf28(void*);
virtual void vf2C();
virtual void vf30();
virtual bool vf34(char*);
virtual bool vf38(char*);
virtual bool vf3C(char*);
void FUN_009AE860();
void FUN_009AE7B0(bool);
GFxCharacter* FUN_009AE890(void*, GFxCharacter*, GFxCharacter*, GFxCharacter*); };
// Selects an object and updates its associated state.
// FUNCTION: 0x009AE890
GFxCharacter* Object::FUN_009AE890(void* arg, GFxCharacter* a, GFxCharacter* b, GFxCharacter* c) {
 if (vf28(arg)) {
  if (a && a->vf94() == 4) {
   if (!b) {
    if (c) {
     RCPtr path;
     FUN_0090F280(&path.p);
     c->FUN_0097B3D0(&path);
     if (vf34(path.Get())) {
      path.Release(); return a;
     }
     if (vf38(path.Get())) { path.Release(); return a; }
     if (vf3C(path.Get())) {
      path.Release();
      return a;
     }
     path.Release();
    }
    FUN_009AE860();
    goto no;
   }
   b->vf94();
   FUN_009AE860();
  }
  no: FUN_009AE7B0(b && b->vf94() == 4 && b->vf140());
 }
 return b;
}


