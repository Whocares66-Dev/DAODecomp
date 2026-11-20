struct GFxMovieDefImplKeyInterface {
    unsigned int unk0[5];
    unsigned char* keyData;
    unsigned int value;
    unsigned int vfunction5(unsigned char* p);
};
unsigned __fastcall FUN_00917DE0(unsigned char* p);

// FUNCTION: 0x00917E60
unsigned int GFxMovieDefImplKeyInterface::vfunction5(unsigned char* p) {
    unsigned int value = *(unsigned int*)(p + 0x10);
    unsigned int result = FUN_00917DE0(*(unsigned char**)(p + 0x14));
    return result ^ (value >> 7) ^ value;
}
