#pragma once

namespace Gff4
{
class TypeWord
{
  public:
    TypeWord()
    {
    }
    operator unsigned int() const
    {
        return value;
    }
    TypeWord(int x) : value(x)
    {
    }
    TypeWord(const TypeWord &o) : value(o.value)
    {
    }
    int IsGenericReference() const;
    unsigned int ClearStructFlag()
    {
        return value &= ~0x40000000u;
    }
    unsigned int value; // +0x0
};
} // namespace Gff4
