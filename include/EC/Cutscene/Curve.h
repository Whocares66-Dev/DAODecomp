#pragma once
#include "Gff4/ListReader.h"

namespace EC
{
namespace Cutscene
{
class CurveListReader : public Gff4::ListReader
{
  public:
    CurveListReader()
    {
        base = 0;
        image = 0;
        imageSize = 0;
        elementType = 0;
    }
    using Gff4::ListReader::operator=;
    // a list and at least one element, tested in place on the reader
    // (ActionSound::Update 0x007D3149: add eax,4)
    __forceinline bool HasKeys() const
    {
        return static_cast<int>(Gff4::ListCount(*this)) > 0;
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
