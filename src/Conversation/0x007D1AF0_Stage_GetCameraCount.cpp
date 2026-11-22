// Candidate for 0x007D1AF0 Stage::GetCameraCount.

#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate legacy companion declarations bundled with the reader headers.
#define ImageView StructReaderImageView
#define TemplateView StructReaderTemplateView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef TemplateView
#undef ImageView
#define StructReader ListElementStructReader
#define ImageView ListReaderImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader

__forceinline Gff4::ListReader GetList(Gff4::StructReader* reader, Gff4::Field* f) {
    Gff4::ListReader r;
    int iVar1 = 0;
    if (f == 0 || (iVar1 = *(int*)(reader->dataPtr + f->offset)) == -1) {
        r.first = 0;
        r.unk4 = 0;
        r.unk8 = 0;
        r.unkC = 0xffffffff;
    } else {
        r.first = (unsigned int*)((char*)reader->image + reader->image->dataBase + iVar1);
        r.unk4 = (unsigned int)reader->image;
        r.unk8 = reader->imageSize;
        r.unkC = f->unk6;
    }
    return r;
}

__forceinline unsigned int Gff4::ListReader::GetCount() {
    if (first != 0)
        return *first;
    return 0;
}

class Stage {
public:
    void* data;
    unsigned size;

    unsigned int GetCameraCount();
};

// FUNCTION: 0x007D1AF0
unsigned int Stage::GetCameraCount()
{
    Gff4::StructReader local20;
    int local10[4];

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&local20);
    Gff4::Field* field = (Gff4::Field*)reinterpret_cast<Gff4::TemplateView*>(local20.GetTemplateView(local10))->FindFieldById(0x2af9);
    Gff4::ListReader list = GetList(&local20, field);
    return list.GetCount();
}
