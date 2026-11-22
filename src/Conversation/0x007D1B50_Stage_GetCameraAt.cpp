// Candidate for 0x007D1900 Stage::GetCameraAt.

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


struct StructReader {
    void* image;
    unsigned int imageSize;
    unsigned int unk8;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
};

struct ListReader {
    int dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int flags;
    void* GetStructElement(void* out, unsigned int index);
};


}

class Stage {
public:
    void* data;
    unsigned size;

    void* GetCameraAt(void* out, unsigned int index);
};

// FUNCTION: 0x007D1B50
void* Stage::GetCameraAt(void* out, unsigned int index)
{
    Gff4::StructReader local20;
    int local10[4];
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&local20);
    void* field = local20.GetTemplateView(local10)->FindFieldById(0x2af9);
    if (field == 0 ||
        (iVar1 = *(int*)(local20.dataPtr + *(int*)((char*)field + 8))) == -1) {
        local30.dataPtr = 0;
        local30.image = 0;
        local30.imageSize = 0;
        local30.flags = 0xffffffff;
    } else {
        unsigned int flags = *(unsigned short*)((char*)field + 4);
        void* img = local20.image;
        int p = (int)img + *(int*)((char*)img + 0x18);
        p += iVar1;
        local30.dataPtr = p;
        local30.image = img;
        local30.imageSize = local20.imageSize;
        local30.flags = flags;
    }
    local30.GetStructElement(out, index);
    return out;
}
