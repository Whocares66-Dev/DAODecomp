struct PagedArray {
    unsigned int Size;
    unsigned int NumPages;
    unsigned int MaxPages;
    unsigned int** Pages;
    unsigned int PageInc;

    void FUN_009E4C40(unsigned int nb);

    inline void PushBack(const unsigned int& val) {
        unsigned int nb = Size >> 8;
        if (nb >= NumPages)
            FUN_009E4C40(nb);
        Pages[nb][Size & 0xff] = val;
        ++Size;
    }
};

struct Self {
    unsigned int pad[0x1c8 / 4];
    PagedArray arr1;
    PagedArray arr2;
};

// Appends three masked values to two paged arrays at +0x1c8 and +0x1dc based on bit 30 flags.
// FUNCTION: 0x009E8FC0
void __fastcall FUN_009E8FC0(Self* self, void*, unsigned int v1, unsigned int v2, unsigned int v3) {
    bool f1 = (v1 & 0x40000000) != 0;
    bool f2 = (v2 & 0x40000000) != 0;
    v1 &= ~0x40000000;
    v2 &= ~0x40000000;
    v3 &= ~0x40000000;
    if (f1 == f2) {
        self->arr1.PushBack(v2);
        self->arr2.PushBack(v2);
        if (f1) {
            self->arr1.PushBack(v1);
            self->arr2.PushBack(v3);
        } else {
            self->arr2.PushBack(v1);
            self->arr1.PushBack(v3);
        }
    } else {
        self->arr1.PushBack(v3);
        self->arr2.PushBack(v3);
        if (f1) {
            self->arr1.PushBack(v1);
            self->arr2.PushBack(v2);
        } else {
            self->arr2.PushBack(v1);
            self->arr1.PushBack(v2);
        }
    }
}
