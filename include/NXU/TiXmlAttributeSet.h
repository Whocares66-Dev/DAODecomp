#pragma once
#include "TiXmlString.h"

namespace NXU
{
class TiXmlAttribute
{
  public:
    TiXmlAttribute(const char *name, const char *value);
    char pad0[0x14];
    TiXmlString name;
    TiXmlString value;
    TiXmlAttribute *prev;
    TiXmlAttribute *next;
    TiXmlAttribute *Next();
};
class TiXmlAttributeSet
{
  public:
    __forceinline TiXmlAttribute *First()
    {
        return sentinel.next == &sentinel ? 0 : sentinel.next;
    }
    void Remove(TiXmlAttribute *attribute);
    TiXmlAttribute *Find(const TiXmlString &name) const;
    TiXmlAttribute sentinel;
};
} // namespace NXU
