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
    unsigned int value; // +0x0 own, 13 files; also: unsigned int v (used, 52 files), int v
                        // (used, 3 files), unsigned int raw (used, 3 files)
};
} // namespace Gff4
