#include <string.h>

struct ScaleformUnknown {
    wchar_t *data;
    int FUN_00985120();
};
class GFxTextAllocator;
GFxTextAllocator* __fastcall FUN_00989E90(void*);
class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

typedef struct {
    struct {
        int pad0[4];
        void* unk10;
        int unk14;
        struct {
            int pad0[4];
            unsigned char unk10;
        } *unk18;
    } *unk0;
    ScaleformUnknown* unk4;
    int pad8[9];
    struct {
        int pad0[7];
        const wchar_t* unk1C;
    } *unk2C;
    unsigned unk30;
    unsigned unk34;
    char pad38[0x2f0 - 0x38];
    char unk2F0;
    wchar_t unk2F2[256];
    wchar_t* unk4F4;
    unsigned unk4F8;
} TextState;


// Copies the text into a terminated buffer, inserting a segment at the specified position.
// FUNCTION: 0x00992960
void __fastcall FUN_00992960(TextState* p)
{
    int enabled = p->unk0->unk18 && (p->unk0->unk18->unk10 & 1) ? 1 : 0;
    p->unk2F0 = (char)enabled;
    p->unk4F4 = 0;
    if ((char)enabled) {
        register unsigned n = p->unk4->FUN_00985120() + p->unk34;
        register wchar_t* dst;
        if (n < 256) {
            dst = p->unk2F2;
        } else {
            FUN_00989E90(p->unk0->unk10);
            dst = (wchar_t*)GMemory::Alloc((n + 1) * sizeof(wchar_t));
        }

        register const wchar_t* src = p->unk4->data;
        if (p->unk34 > 0) {
            memcpy(dst, src, p->unk30 * sizeof(wchar_t));
            src += p->unk30;
            memcpy(dst + p->unk30, p->unk2C->unk1C, p->unk34 * sizeof(wchar_t));
            unsigned pos = p->unk30;
            memcpy(dst + (p->unk34 + pos), src, (p->unk4->FUN_00985120() - pos) * sizeof(wchar_t));
        } else {
            memcpy(dst, src, n * sizeof(wchar_t));
        }

        dst[n] = 0;
        p->unk4F4 = dst;
        p->unk4F8 = n;
    }
}
