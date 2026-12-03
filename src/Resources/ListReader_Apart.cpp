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

#include "ECBase/ECString.h"

namespace Gff4
{
ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset);
}

// From src/Resources/0x0058C970_Gff4_ListReader_GetElement.cpp
// FUNCTION: 0x0058C970
void *Gff4::ListReader::GetElement(void *out, unsigned int index)
{
    volatile int local = 0;
    reinterpret_cast<void *(__cdecl *)(void *, void *, int)>(&Gff4::ReadWString)(out, base, fieldBase + index * 4 + 4);
    return out;
}
