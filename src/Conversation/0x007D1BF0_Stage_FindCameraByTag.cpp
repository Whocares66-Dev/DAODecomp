#include <wchar.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


struct StructReader {
    void* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    wchar_t* ReadStringPtr(void* field, void* defaultValue);
};

struct ListReader {
    int dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int flags;
    void GetStructElement(void* out, unsigned int index);
};


}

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
    void* field = locals.local20.GetTemplateView(locals.local10)->FindFieldById(0x2af9);
    int off = 0;
    if (field == 0 ||
        (off = *(int*)(locals.local20.dataPtr + *(int*)((char*)field + 8))) == -1) {
        locals.local30.dataPtr = 0;
        locals.local30.image = 0;
        locals.local30.imageSize = 0;
        locals.local30.flags = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = locals.local20.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += off;
        locals.local30.dataPtr = p;
        locals.local30.image = img;
        locals.local30.imageSize = locals.local20.imageSize;
        locals.local30.flags = flags;
    }
    count = locals.local30.dataPtr ? *(unsigned int*)locals.local30.dataPtr : 0;
    idx = 0;
    if (idx < count) {
        void* def = &DAT_00adef14;
        do {
            locals.local30.GetStructElement(&locals.local20, idx);
            void* fld = locals.local20.GetTemplateView(locals.local10)->FindFieldById(1);
            const wchar_t* a = locals.local20.ReadStringPtr(fld, &def);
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
