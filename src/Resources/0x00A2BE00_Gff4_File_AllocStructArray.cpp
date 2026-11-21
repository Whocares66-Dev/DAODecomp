#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


class Sub40 {
public:
    void FUN_00827140(void* a, void* b);
};

class File {
public:
    void* GetTemplateView(void* out, unsigned int index);
    unsigned int GetStructAlignment(void* view);
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
    char pad0[0x40];
    Sub40 unk40;
    unsigned int AllocStructArray(unsigned int templateIndex, int count, const void* data);
};
}

// FUNCTION: 0x00A2BE00
unsigned int Gff4::File::AllocStructArray(unsigned int templateIndex, int count, const void* data)
{
    if (count == 0) {
        return 0xffffffff;
    }
    unsigned int pair[2];
    unsigned int tmp[3];
    int view[4];
    GetTemplateView(view, templateIndex);
    unsigned int size = (unsigned int)((Gff4::TemplateView*)view)->GetStructSize();
    unsigned int alignment = GetStructAlignment(view);
    unsigned int result = AppendData(size, alignment, data, true, count);
    pair[0] = result;
    pair[1] = templateIndex | 0xc0000000;
    unk40.FUN_00827140(tmp, pair);
    return result;
}
