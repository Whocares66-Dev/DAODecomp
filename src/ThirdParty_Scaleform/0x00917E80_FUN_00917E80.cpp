struct GFxMovieDefImplKeyInterface {
    char FUN_00917E00(int b);
    bool vfunction6(int param1, int* param2);
};
__forceinline int compare(int a, int b) {
    if (*(int*)(a+0x10) == *(int*)(b+0x10) && ((GFxMovieDefImplKeyInterface*)*(int*)(a+0x14))->FUN_00917E00(*(int*)(b+0x14))) return 1;
    return 0;
}
// Compares a key's interface and associated fields.
// FUNCTION: 0x00917E80
bool GFxMovieDefImplKeyInterface::vfunction6(int param1, int* param2) {
    if (this != (GFxMovieDefImplKeyInterface*)*param2) return false;
    int result = compare(param1, param2[1]); return *(bool*)&result;
}

