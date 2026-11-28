#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)

namespace Gff4
{
}

namespace Gff4
{
struct StructBuf
{
    int a, b, c, d;
};
} // namespace Gff4

namespace Gff4
{
void *__cdecl ReadWString(void *out, void *base, int fieldOffset);
}

// From src/Resources/0x00456230_Gff4_ListReader_GetCount.cpp
// FUNCTION: 0x00456230
unsigned int Gff4::ListReader::GetCount()
{
    if (first != 0)
    {
        return *first;
    }
    return 0;
}

// From src/Resources/0x004D5120_Gff4_ListReader_GetStructReader.cpp
// FUNCTION: 0x004D5120
Gff4::StructReader Gff4::ListReader::GetStructReader(unsigned int index)
{
    return StructReader((int)imageAddress, (int)imageSize, elements[index + 1], (int)elementType);
}

// From src/Resources/0x004D5440_Gff4_ListReader_GetElementTemplateView.cpp
// FUNCTION: 0x004D5440
Gff4::ImageView *Gff4::ListReader::GetElementTemplateView(void *out)
{
    Gff4::ImageView view;
    view.unk0 = imageAddress;
    view.unk4 = imageSize;
    view.GetTemplateView(out, elementType);
    return (Gff4::ImageView *)out;
}

// From src/Resources/0x004D5470_Gff4_ListReader_GetStructElement.cpp
// FUNCTION: 0x004D5470
Gff4::StructReader Gff4::ListReader::GetStructElement(unsigned int index)
{
    StructBuf buf;
    int size = ((TemplateView *)GetElementTemplateView(&buf))->GetStructSize();
    return StructReader(imageSize, elementType, imageAddress, size * index + 4 + listAddress);
}

// From src/Resources/0x00587D30_Gff4_ListReader_IsValid.cpp
// FUNCTION: 0x00587D30
int Gff4::ListReader::IsValid()
{
    if (listAddress != 0 && imageAddress != -1)
    {
        return 1;
    }
    return 0;
}

// From src/Resources/0x0058C970_Gff4_ListReader_GetElement.cpp
// FUNCTION: 0x0058C970
void *Gff4::ListReader::GetElement(void *out, unsigned int index)
{
    volatile int local = 0;
    Gff4::ReadWString(out, base, fieldBase + index * 4 + 4);
    return out;
}
