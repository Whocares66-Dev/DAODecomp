#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct State { int pad[3]; };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00924F90(void*);
void __fastcall FUN_00926390(void*);
struct Ref { int unk0, unk4; LONG count; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
 int unk18; State unk1C; void* unk28; int unk2C;
 virtual ~GASObject() throw() {
  void* p = unk28; if (p) { FUN_00926390(p); GMemory::Free(p); }
  FUN_00980BF0(&unk1C); FUN_00924F90(&unk18);
 }
};
class GASSoundObject { public: GASObject object; Ref* unk30; int unk34; ~GASSoundObject() throw(); };
// Releases the sound reference and destroys the object.
// FUNCTION: 0x009B9A70
GASSoundObject::~GASSoundObject() throw() {
 Ref* p = unk30;
 if (InterlockedExchangeAdd(&p->count,-1) - 1 == 0) GMemory::Free(p);

}




