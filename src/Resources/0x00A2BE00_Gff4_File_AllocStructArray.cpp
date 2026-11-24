#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2BE00
unsigned int Gff4::FlatFile::AllocStructArray(unsigned int templateIndex, int count, const void* data)
{
    if (count == 0) {
        return 0xffffffff;
    }
    TemplateView view;
    GetTemplateView(&view, templateIndex);
    unsigned int size = (unsigned int)view.GetStructSize();
    unsigned int alignment = GetStructAlignment(&view);
    unsigned int r = AppendData(size, alignment, data, true, count);
    refs.insert(RefMap::value_type(r, templateIndex | 0xc0000000));
    return r;
}
