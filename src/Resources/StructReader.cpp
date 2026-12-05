#include "PCH/ResourcesPCH.h"
#include "Gff4/StructReader.h"
#include "LocString.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
typedef std::wstring WideString;

namespace Gff4
{

} // namespace Gff4

// The by-value overload: the same code, folded with the one above by the linker (/OPT:ICF).
Gff4::TemplateView Gff4::StructReader::GetTemplateView()
{
    struct Q
    {
        int lo, hi;
    } q;
    TemplateView view;
    ((ImageView *)GetQword_0x0((unsigned int *)&q))->GetTemplateView(&view, typeIndex);
    return view;
}

// Folded with 0x00880550 (copies the first two dwords into out).
unsigned int *Gff4::StructReader::GetQword_0x0(unsigned int *out)
{
    unsigned int *__restrict dst = out;
    dst[0] = reinterpret_cast<unsigned int>(image);
    dst[1] = imageSize;
    return dst;
}
