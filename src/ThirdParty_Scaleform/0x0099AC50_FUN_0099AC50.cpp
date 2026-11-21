class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
struct Ref { char pad[8]; struct VTable { void* p; void (__fastcall *release)(Ref*, int); }* vt; };
struct RefPtr { Ref* p; ~RefPtr() throw() { if (p) p->vt->release(p,0); } };
namespace GMemory { void __stdcall Free(void*); }
struct Array { int* data; void FUN_00986B80(int); bool FUN_009DC640(int); __forceinline ~Array() throw() { FUN_00986B80(0); if (data) GMemory::Free(data); } };
struct Stub { ~Stub() throw(); };
class T984FA0 : public Stub { public: char pad[12]; RefPtr ref; Array array; void Clear(int); __forceinline ~T984FA0() throw() {} };

void* __fastcall FUN_009940B0(char*);
class GFxTextCompositionString : public GRefCountBaseImpl {
public:
 RefPtr unk10; struct Context { char pad[16]; char* ptr; }* unk14; RefPtr unk18; T984FA0 unk1C; char pad30[0x70]; int unkA0[10];
 virtual ~GFxTextCompositionString() throw();
};
// Releases the composition's resources and reference-counted members.
// FUNCTION: 0x0099AC50
GFxTextCompositionString::~GFxTextCompositionString() throw() {
 Array* heap = (Array*)FUN_009940B0(unk14->ptr);
 for (int i=0; i<10; ++i) heap->FUN_009DC640(unkA0[i]);
 unk1C.Clear((int)unk18.p);
}



