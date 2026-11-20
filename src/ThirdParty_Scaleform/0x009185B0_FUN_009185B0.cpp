struct Third;
struct Second {
    int pad0[7];
    Third* unk1C;
};
struct Third {
    int pad0[7];
    void FUN_00917320(unsigned int);
};
struct First {
    int pad0[4];
    Second* unk10;
};
struct GFxMovieDefImpl {
    int pad0[7];
    First* unk1C;
    void vfunction14(unsigned int);
};

// Follows nested object pointers and forwards the argument to the final object's method.
// FUNCTION: 0x009185B0
void GFxMovieDefImpl::vfunction14(unsigned int value) {
    unk1C->unk10->unk1C->FUN_00917320(value);
}
