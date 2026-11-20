namespace Fesl {
class Allocator {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6();
 virtual void* Allocate(unsigned, int);
 static Allocator* GetInstance();
};
}
namespace Physics { class MemoryReadStream { public: void vfunction8(const char*); }; }
typedef struct { int a, b, c; Physics::MemoryReadStream name; void FUN_00434E40(int); } FeslVectorData;
void __fastcall FUN_00433800(void*);
// Initializes the vector storage and reserves space when requested.
// FUNCTION: 0x00435990
void __fastcall FUN_00435990(FeslVectorData** self, void*, int count) {
 FUN_00433800(self);
 if (!*self) {
  FeslVectorData* p = (FeslVectorData*)Fesl::Allocator::GetInstance()->Allocate(16, 0);
  *self = p;
  if (p) { p->a = 0; p->b = 0; p->c = 0; p->name.vfunction8("EASTL vector"); }
 }
 if (count > 0) (*self)->FUN_00434E40(count);
}

