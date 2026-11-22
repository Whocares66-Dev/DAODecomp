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

extern char DAT_00adef14;

class Stage {
public:
    void* data;
    unsigned size;

    void FindCameraByTag(void* out, const wchar_t* tag);
};

// FUNCTION: 0x007D1BF0
void Stage::FindCameraByTag(void* out, const wchar_t* tag)
{
    struct Locals { Gff4::ListReader local30; Gff4::StructReader local20; int local10[4]; } locals;
    unsigned int count;
    unsigned int idx;

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&locals.local20);
    void* field = reinterpret_cast<Gff4::TemplateView*>(locals.local20.GetTemplateView(locals.local10))->FindFieldById(0x2af9);
    int off = 0;
    if (field == 0 ||
        (off = *(int*)(locals.local20.dataPtr + *(int*)((char*)field + 8))) == -1) {
        locals.local30.unk0 = 0;
        locals.local30.unk4 = 0;
        locals.local30.unk8 = 0;
        locals.local30.unkC = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = locals.local20.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += off;
        locals.local30.unk0 = p;
        locals.local30.unk4 = (unsigned int)img;
        locals.local30.unk8 = locals.local20.imageSize;
        locals.local30.unkC = flags;
    }
    count = locals.local30.unk0 ? *(unsigned int*)locals.local30.unk0 : 0;
    idx = 0;
    if (idx < count) {
        void* def = &DAT_00adef14;
        do {
            (locals.local30.*reinterpret_cast<void (Gff4::ListReader::*)(void*, unsigned int)>(&Gff4::ListReader::GetStructElement))(&locals.local20, idx);
            void* fld = reinterpret_cast<Gff4::TemplateView*>(locals.local20.GetTemplateView(locals.local10))->FindFieldById(1);
            const wchar_t* a = (const wchar_t*)locals.local20.ReadStringPtr(fld, &def);
            int r = wcscmp(a, tag);
            if (r == 0) {
                *(Gff4::StructReader*)out = locals.local20;
                return;
            }
            ++idx;
        } while (idx < count);
    }
    unsigned int* o = (unsigned int*)out;
    o[0] = 0;
    o[1] = 0;
    o[3] = 0;
}
