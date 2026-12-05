// The original translation unit of the object 0x004E4300..0x004E45D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"

// FUNCTION: 0x004E4300
inline __declspec(noinline) unsigned Gff4::StructReader::ReadDword(void *field, unsigned *value)
{
    if (field)
    {
        unsigned buf[2];
        StructReader *s = this;
        unsigned *q = s->GetQword_0x0(buf);
        ImageHeader *image = reinterpret_cast<ImageHeader *>(*q);
        char *data = reinterpret_cast<char *>(image) + image->dataBase;
        return ReadDwordAt(data, static_cast<Field *>(field)->offset + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

// From src/Resources/0x004E4430_Gff4_StructReader_ReadDwordById.cpp
// FUNCTION: 0x004E4430
unsigned int Gff4::StructReader::ReadDwordById(unsigned int fieldId, unsigned int *value)
{
    Gff4::TemplateView buf;
    Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadDword(field, value);
}
