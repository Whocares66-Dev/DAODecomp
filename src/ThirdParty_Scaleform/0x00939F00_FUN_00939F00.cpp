#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4,unk8,unkC; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int pad[7]; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); };
class RefThing { public: int pad[3]; int* FUN_00419080(); };
struct RefVTable { void (__fastcall *unused)(void*, int); void (__fastcall *release)(void*, int); };
struct RefObject { int pad[2]; RefVTable* vtable; };
class GASKeyAsObject : public GASObject {
public:
 class KeyListener : public GRefCountBaseImpl {
 public:
  GASKeyAsObject* unk10;
  virtual ~KeyListener() throw();
  __forceinline KeyListener(GASKeyAsObject* p) throw() : unk10(p) {}
  __forceinline void* operator new(size_t n) throw() { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 };
 virtual ~GASKeyAsObject() throw();
 int unk30,unk34,unk38,unk3C,unk40,unk44,unk48;
 char unk4C; int unk50; int* unk54; RefThing* unk58; KeyListener* unk5C;
 GASKeyAsObject(RefThing*) throw();
};
// Initializes key state and creates its listener.
// FUNCTION: 0x00939F00
GASKeyAsObject::GASKeyAsObject(RefThing* p) throw() : GASObject(0) {
 unk30=0; unk34=0; unk38=0; unk3C=0; unk40=0; unk44=0; unk48=0; unk4C=0; unk50=0; unk54=0; unk58=p;
 if (p) { int* q=p->FUN_00419080(); int* old=unk54; if (old && --*old==0) GMemory::Free(old); unk54=q; } else unk54=0;
 unk5C=0;
 KeyListener* listener=new KeyListener(this);
 if (unk5C) ((RefObject*)unk5C)->vtable->release(unk5C,0);
 unk5C=listener;
}

