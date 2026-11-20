namespace Fesl {
class Allocator { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* Allocate(int, int); static Allocator* GetInstance(); };
}
class FeslObject { public: virtual void v0(); virtual int Get(); };
class FeslCollection { public: virtual void v0(); virtual int Count(); virtual void v2(); virtual FeslObject* At(int); char pad[12]; };
class FeslContext { public:
 char pad[0x60]; FeslCollection a; FeslCollection b; char pad80[0x60]; char* begin; char* end;
 void FUN_0043FB30(); void FUN_0043B6F0(); void FUN_00440600(int**, int*);
};
// Collects values from two collections into an allocated array.
// FUNCTION: 0x00440600
void FeslContext::FUN_00440600(int** out, int* count) {
 FUN_0043FB30(); FUN_0043B6F0();
 *count = (end - begin) / 100;
 int* result = (int*)Fesl::Allocator::GetInstance()->Allocate(*count * 4, 2);
 int i = 0;
 for (; i < a.Count(); ++i) result[i] = a.At(i)->Get();
 int j = 0;
 for (; j < b.Count(); ++j) result[i+j] = b.At(j)->Get();
 *out = result;
}
