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
    void* ReadStringPtr(void* field, void** defaultValue);
};

struct ListReader {
    int dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int flags;
    void GetStructElement(void* out, unsigned int index);
};


}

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
    void* field = locals.reader.GetTemplateView(locals.tmp)->FindFieldById(0x2af8);
    int iVar1 = 0;
    if (field == 0 || (iVar1 = *(int*)(locals.reader.dataPtr + *(int*)((char*)field + 8))) == -1) {
        locals.list.dataPtr = 0;
        locals.list.image = 0;
        locals.list.imageSize = 0;
        locals.list.flags = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = locals.reader.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += iVar1;
        locals.list.dataPtr = p;
        locals.list.image = img;
        locals.list.imageSize = locals.reader.imageSize;
        locals.list.flags = flags;
    }
    unsigned int count = locals.list.dataPtr ? *(unsigned int*)locals.list.dataPtr : 0;

    unsigned int i = 0;
    if (count > 0) {
        void* def = &DAT_00ADEF14;
        do {
            locals.list.GetStructElement(&locals.reader, i);
            void* f1 = locals.reader.GetTemplateView(locals.tmp)->FindFieldById(1);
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
