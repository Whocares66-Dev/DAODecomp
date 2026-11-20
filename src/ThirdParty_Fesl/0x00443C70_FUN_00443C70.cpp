struct Src;
struct FeslFields { int pad[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
struct Sink { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(FeslFields*,int,int,int,int,int,int); };
struct Mid { virtual void v0(); virtual Sink* v1(); };
Mid* FUN_0041E250();
namespace Fesl { struct Allocator { static int GetInstance(); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual unsigned char* alloc(int,int); virtual void free(void*,int); }; }
struct Fesl_Holder { void FUN_00443B80(Src*,const int*); void FUN_00443C70(int,int,const int*); };
// Allocates a buffer, fills it through the service and submits the resulting fields.
// FUNCTION: 0x00443C70
void Fesl_Holder::FUN_00443C70(int a,int count,const int* values) {
 int size=(count+8)*32;
 unsigned char* p=((Fesl::Allocator*)Fesl::Allocator::GetInstance())->alloc(size,2);
 FeslFields src;
 src.FUN_00424460(p,size);
 FUN_0041E250()->v1()->v10(&src,0,0,0,0,a,count);
 FUN_00443B80((Src*)&src,values);
 ((Fesl::Allocator*)Fesl::Allocator::GetInstance())->free(p,2);
 ((FUN_004244C0_Class*)&src)->Init();
}

