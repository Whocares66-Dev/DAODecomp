// Keep Windows SDK declarations distinct from the VC8 intrinsics.
#define _interlockedbittestandset windows_interlockedbittestandset
#define _interlockedbittestandreset windows_interlockedbittestandreset
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate companion declarations supplied by the legacy verified headers.
#define wstring StructReaderWString
#define ImageView StructReaderImageView
#define TemplateView StructReaderTemplateView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef TemplateView
#undef ImageView
#undef wstring
#define StructReader ListElementStructReader
#define ImageView ListReaderImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader

enum ReaderPlacement { readerPlacement };
__forceinline void* operator new(unsigned int, void* p, ReaderPlacement) throw() { return p; }

struct Vec4 {
    float x, y, z, w;
};
__declspec(align(16)) struct Vec4A {
    float x, y, z, w;
};

namespace EC {
class ChunkManager {
public:
    char pad0[0x80];
    std::wstring* field80;
    int field84;
    char pad1[0x90 - 0x88];
    Vec4 field90;
    void ReadTreeControllers(void* gff);
};
}

// FUNCTION: 0x005CFED0
void EC::ChunkManager::ReadTreeControllers(void* gff)
{
    Gff4::StructReader* sr = (Gff4::StructReader*)gff;
    __declspec(align(16)) struct Locals {
        Vec4 out;

        union { Gff4::StructReader tmp; Vec4 def; } u;
        Gff4::ListReader list;
        Gff4::TemplateView view2;
    } l;
    sr->ReadList(&l.list, ((Gff4::TemplateView*)sr->GetTemplateView(&l.u.tmp))->FindFieldById(0xd1b));
    unsigned int* lp = (unsigned int*)l.list.base;
    if (lp != 0) {
        unsigned int count = *lp;
        if (count != 0) {
            this->field84 = count;
            std::wstring* arr = new std::wstring[count];
            this->field80 = arr;
            int i = 0;
            if (i < this->field84) {
            void* s = (void*)i;
            int off = 0;
            do {
                new (&l.u.tmp, readerPlacement) Gff4::ListElementStructReader(l.list.GetStructElement(i));
                void* f2 = ((Gff4::TemplateView*)l.u.tmp.GetTemplateView(&l.out))->FindFieldById(0xd19);
                const wchar_t* str = (const wchar_t*)l.u.tmp.ReadStringPtr(f2, &s);
                ((ECBase::ECString*)((char*)this->field80 + off))->Assign(str);
                off += 0x1c;
                ++i;
            } while (i < this->field84);
            }
        }
    }
    if (((Gff4::TemplateView*)sr->GetTemplateView(&l.u.tmp))->FindFieldById(0xd31) != 0) {
        l.u.def.x = 0.0f;
        l.u.def.y = 0.0f;
        l.u.def.z = 0.0f;
        l.u.def.w = 1.0f;
        sr->ReadFloatVector4(&l.out, ((Gff4::TemplateView*)sr->GetTemplateView(&l.view2))->FindFieldById(0xd31), &l.u.def);
        if (&this->field90 != (Vec4*)&l.out) {
            this->field90 = *(Vec4*)&l.out;
        }
    }
}
