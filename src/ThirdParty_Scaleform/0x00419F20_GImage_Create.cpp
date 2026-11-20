#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GImage {
public:
    struct VTable { void* unk0; void (__fastcall *unk4)(GImage*, int); };
    int unk0, unk4;
    VTable* unk8;
    int unkC, unk10, unk14, unk18, unk1C;
    void* unk20;
    int unk24, unk28, unk2C, unk30, unk34;
    GImage(int, unsigned, unsigned) throw();
    void* operator new(unsigned size) throw() { GImage* p = (GImage*)GMemory::Alloc(size); if (p) { p->unk4 = 0x56471e89; p->unk8 = (VTable*)0x9fe1234a; } return p; }
    static GImage* __stdcall Create(int, unsigned, unsigned);
};
// FUNCTION: 0x00419F20
GImage* __stdcall GImage::Create(int format, unsigned width, unsigned height)
{
    GImage* p = new GImage(format, width, height);
    if (!p->unk20 || !width || !height) {
        p->unk8->unk4(p, 0);
        p = 0;
    }
    return p;
}



