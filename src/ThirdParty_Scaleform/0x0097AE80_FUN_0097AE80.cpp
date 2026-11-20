struct Key { char* value; };
struct FUN_0090DA20_Type { char* value; bool Compare(const Key& other) const; };
__forceinline int CompareKeys(int a, int* b) {
    if (*(int*)(a + 0x10) == *(int*)((char*)b + 0x10) && *(int*)(a + 0x14) == *(int*)((char*)b + 0x14) && ((FUN_0090DA20_Type*)(*(int*)(a + 0x18) + 0x18))->Compare(*(Key*)(*(int*)((char*)b + 0x18) + 0x18))) return 1;
    return 0;
}
class GFxImageFileKeyInterface { public: unsigned char vfunction6(int param_1, int* param_2); };
// Compares the interface and its two associated keys.
// FUNCTION: 0x0097AE80
unsigned char GFxImageFileKeyInterface::vfunction6(int param_1, int* param_2) {
    if (this != (GFxImageFileKeyInterface*)*param_2) return false;
    return CompareKeys(param_1, (int*)param_2[1]);
}

