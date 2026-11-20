struct Result {
    Result* Init(int** param_1);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct FUN_00964E30_this {
    int pad0[0x13c / 4];
    int* unk13C;
    int pad140[(0x1c4 - 0x140) / 4];
    Result* result;
    void FUN_00964E30(float value);
};
// Lazily creates a result, stores the supplied value, and points its data field at that value.
// FUNCTION: 0x00964E30
void FUN_00964E30_this::FUN_00964E30(float value) {
    if (result == 0) {
        Result* p = (Result*)GMemory::Alloc(0x14);
        result = p != 0 ? p->Init(&unk13C) : 0;
    }
    *(float*)((char*)result + 4) = value;
    *((unsigned char*)result + 0x10) |= 2;
    *(void**)((char*)result + 0xc) = (char*)result + 4;
}


