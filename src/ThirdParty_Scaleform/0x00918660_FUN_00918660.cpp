class GFxMovieDefImpl {
public:
    char pad0[0x1c];
    char* field_0x1C;
    int FUN_00918660();
};

// FUNCTION: 0x00918660
int GFxMovieDefImpl::FUN_00918660() {
    volatile int* value = (volatile int*)(field_0x1C + 0x90);
    return *value;
}
