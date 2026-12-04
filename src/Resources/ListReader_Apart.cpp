#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "ECBase/ECString.h"

namespace Gff4
{
ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset);
}

// From src/Resources/0x0058C970_Gff4_ListReader_GetElement.cpp
// FUNCTION: 0x0058C970
ECBase::ECString Gff4::ListReader::GetElement(unsigned int index)
{
    return Gff4::ReadWString(base, fieldBase + index * 4 + 4);
}
