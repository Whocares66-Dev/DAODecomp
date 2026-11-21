struct Src { int pad[16]; };
struct FeslFields { int pad[16]; void* FUN_00424460(unsigned char*, int); void FUN_004244C0(); };
struct Fesl_Holder { void FUN_00443B80(Src*, const int*); void FUN_00443E60(int*, unsigned, int*, const int*); };
namespace Fesl { struct Allocator { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual unsigned char* Allocate(unsigned, int); virtual void Free(void*, int); static Allocator* GetInstance(); }; }
struct FeslService { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(FeslFields*, int, int, void*, unsigned); virtual void v10(FeslFields*, int, int, int*, unsigned, int, int); };
struct FeslTop { virtual void v0(); virtual FeslService* v1(); };
FeslTop* FUN_0041E250();
struct Pair { int a, b; };
// Builds a request from one or two arrays and submits it.
// FUNCTION: 0x00443E60
void Fesl_Holder::FUN_00443E60(int* a, unsigned count, int* b, const int* values) {
 FeslFields fields;
 unsigned char* mem;
 if (!b) {
  unsigned size=count*0x50+0x100;
  mem=Fesl::Allocator::GetInstance()->Allocate(size,2);
  fields.FUN_00424460(mem,size);
  FUN_0041E250()->v1()->v10(&fields,0,0,a,count,0,0);
  FUN_00443B80((Src*)&fields,values);
 } else {
  unsigned size=count*0x70+0x100;
  mem=Fesl::Allocator::GetInstance()->Allocate(size,2);
  fields.FUN_00424460(mem,size);
  Pair* pairs=(Pair*)Fesl::Allocator::GetInstance()->Allocate(count*8,2);
  for (unsigned i=0;i<count;i++) { pairs[i].a=b[i]; pairs[i].b=a[i]; }
  FUN_0041E250()->v1()->v9(&fields,0,0,pairs,count);
  FUN_00443B80((Src*)&fields,values);
  Fesl::Allocator::GetInstance()->Free(pairs,2);
 }
 Fesl::Allocator::GetInstance()->Free(mem,2);
 fields.FUN_004244C0();
}
