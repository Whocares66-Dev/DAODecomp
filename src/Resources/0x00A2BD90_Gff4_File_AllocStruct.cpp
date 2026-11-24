#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2BD90
unsigned int Gff4::FlatFile::AllocStruct(unsigned int templateIndex, const void* data)
{
    TemplateView view;
    GetTemplateView(&view, templateIndex);
    unsigned int size = view.GetStructSize();
    unsigned int alignment = GetStructAlignment(&view);
    unsigned int r = AppendData(size, alignment, data, false, 0);
    refs.insert(RefMap::value_type(r, templateIndex | 0x40000000));
    return r;
}
