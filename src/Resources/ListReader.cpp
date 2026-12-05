#include "PCH/ResourcesPCH.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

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
ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset);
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
