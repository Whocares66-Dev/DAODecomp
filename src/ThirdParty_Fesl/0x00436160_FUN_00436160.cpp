namespace Physics { struct MemoryReadStream { void vfunction8(const char*); }; }
namespace Fesl { class Allocator { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* Allocate(int, int); static Allocator* GetInstance(); }; }
struct FeslVector { int unk0, unk4, unk8; Physics::MemoryReadStream unkC; void FUN_00434E40(int); };
struct FeslState { FeslVector* unk0; void FUN_00433890(); void FUN_00436160(int); };
// Initializes the vector if needed and reserves the requested capacity.
// FUNCTION: 0x00436160
void FeslState::FUN_00436160(int n) {
 FUN_00433890();
 if (!unk0) {
  unk0 = (FeslVector*)Fesl::Allocator::GetInstance()->Allocate(16, 0);
  FeslVector* p = unk0; if (p) { p->unk0 = 0; p->unk4 = 0; p->unk8 = 0; p->unkC.vfunction8("EASTL vector"); }
 }
 if (n > 0) unk0->FUN_00434E40(n);
}

