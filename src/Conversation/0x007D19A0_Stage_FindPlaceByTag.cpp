#include <wchar.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate legacy companion declarations in the adopted headers.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef TemplateView
#define StructReader ListReaderStructReader
#define ImageView ListReaderImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader

extern int DAT_00ADEF14;

class Stage {
public:
    void* data;
    unsigned size;

    void FindPlaceByTag(void* out, const wchar_t* tag);
};

// FUNCTION: 0x007D19A0
void Stage::FindPlaceByTag(void* out, const wchar_t* tag)
{
    struct { Gff4::ListReader list; Gff4::StructReader reader; int tmp[4]; } locals;

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&locals.reader);
    void* field = reinterpret_cast<Gff4::TemplateView*>(locals.reader.GetTemplateView(locals.tmp))->FindFieldById(0x2af8);
    int iVar1 = 0;
    if (field == 0 || (iVar1 = *(int*)(locals.reader.dataPtr + *(int*)((char*)field + 8))) == -1) {
        locals.list.unk0 = 0;
        locals.list.unk4 = 0;
        locals.list.unk8 = 0;
        locals.list.unkC = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = locals.reader.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += iVar1;
        locals.list.unk0 = p;
        locals.list.unk4 = (unsigned int)img;
        locals.list.unk8 = locals.reader.imageSize;
        locals.list.unkC = flags;
    }
    unsigned int count = locals.list.unk0 ? *(unsigned int*)locals.list.unk0 : 0;

    unsigned int i = 0;
    if (count > 0) {
        void* def = &DAT_00ADEF14;
        do {
            (locals.list.*reinterpret_cast<void (Gff4::ListReader::*)(void*, unsigned int)>(&Gff4::ListReader::GetStructElement))(&locals.reader, i);
            void* f1 = reinterpret_cast<Gff4::TemplateView*>(locals.reader.GetTemplateView(locals.tmp))->FindFieldById(1);
            const wchar_t* pa = (const wchar_t*)locals.reader.ReadStringPtr(f1, &def);
            if (wcscmp(pa, tag) == 0) {
                *(Gff4::StructReader*)out = locals.reader;
                return;
            }
            i = i + 1;
        } while (i < count);
    }
    *(int*)out = 0;
    *(int*)((char*)out + 4) = 0;
    *(int*)((char*)out + 0xc) = 0;
}
