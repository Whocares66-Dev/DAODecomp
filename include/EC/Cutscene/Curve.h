#pragma once
// Some includers temporarily rename the Gff4 reader types around this header.
#pragma push_macro("ListReader")
#pragma push_macro("StructReader")
#undef ListReader
#undef StructReader
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

#include "Gff4/Field.h"
#include <stddef.h>

namespace EC
{
namespace Cutscene
{
struct CurveOutSlot
{
    void *ptr;
};
} // namespace Cutscene
} // namespace EC

__forceinline void *__cdecl operator new(size_t, EC::Cutscene::CurveOutSlot slot) throw()
{
    return slot.ptr;
}

namespace EC
{
namespace Cutscene
{
class CurveListReader : public Gff4::ListReader
{
  public:
    CurveListReader()
    {
        elements = 0;
        imageAddress = 0;
        imageSize = 0;
        elementType = 0;
    }
    using Gff4::ListReader::operator=;
    using Gff4::ListReader::GetStructElement;
    // a list and at least one element, tested in place on the reader
    // (ActionSound::Update 0x007D3149: add eax,4)
    __forceinline bool HasKeys() const
    {
        return elements && *elements > 0;
    }
    __forceinline Gff4::StructReader *GetStructElement(void *out, unsigned int index)
    {
        CurveOutSlot slot = {out};
        return ::new (slot) Gff4::StructReader(Gff4::ListReader::GetStructElement(index));
    }
};
class Curve
{
  public:
    int GetVertexCount();
    float GetVertexTime(unsigned int index);
    float GetVertexValue(unsigned int index);
    Curve(Gff4::StructReader *gff4Struct);
    float ValueAt(float time);
    float SlopeAt(float t);
    // inline where the exe tests the vertex list in place (ActionSound::Update
    // 0x007DA4D7): a list and at least one key
    __forceinline bool HasVertices() const
    {
        return vertices.HasKeys();
    }

  private:
    float baseValue;                // 0x00
    CurveListReader vertices;       // 0x04
    CurveListReader transitions;    // 0x14
    unsigned char hasValueOverride; // 0x24
    float overrideValue;            // 0x28; sizeof(Curve) == 0x2C
};
} // namespace Cutscene
} // namespace EC

#pragma pop_macro("StructReader")
#pragma pop_macro("ListReader")
