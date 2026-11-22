// Candidate for 0x007D1900 Stage::GetCameraAt.

#include <stddef.h>
__forceinline void* operator new(size_t, void* p) throw() { return p; }
#include "Gff4/TemplateView.h"
#include "Gff4/ImageView.h"
#define StructReader ListElementReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef TemplateView

class Stage {
public:
    void* data;
    unsigned size;

    Gff4::ListElementReader GetCameraAt(unsigned int index);
};

// FUNCTION: 0x007D1B50
Gff4::ListElementReader Stage::GetCameraAt(unsigned int index)
{
    Gff4::StructReader local20;
    int local10[4];
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&local20);
    void* field = ((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2af9);
    if (field == 0 ||
        (iVar1 = *(int*)(local20.dataPtr + *(int*)((char*)field + 8))) == -1) {
        local30.unk0 = 0;
        local30.unk4 = 0;
        local30.unk8 = 0;
        local30.unkC = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = local20.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += iVar1;
        local30.unk0 = p;
        local30.unk4 = (unsigned int)img;
        local30.unk8 = local20.imageSize;
        local30.unkC = flags;
    }
    return local30.GetStructElement(index);
}
