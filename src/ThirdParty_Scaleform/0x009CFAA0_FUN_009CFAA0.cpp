struct Data { int pad[3]; };
struct FUN_009CF450 { FUN_009CF450* Init(unsigned char* param); };
void __fastcall FUN_009CEB60(Data* p);
namespace GMemory { void* __stdcall Alloc(unsigned int size); void __stdcall Free(void* ptr); }
struct Owner { int pad[3]; FUN_009CF450* data; void Replace(unsigned char* param); };
// Replaces the owned Scaleform data object with a newly allocated initialized object.
// FUNCTION: 0x009CFAA0
void Owner::Replace(unsigned char* param) {
    FUN_009CF450* old = data;
    if (old) { FUN_009CEB60((Data*)old); GMemory::Free(old); }
    FUN_009CF450* fresh = (FUN_009CF450*)GMemory::Alloc(0x28);
    data = fresh ? fresh->Init(param) : (FUN_009CF450*)0;
}
