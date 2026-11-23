#pragma once
#include "TiXmlString.h"

namespace NXU {
class TiXmlAttribute {
public:
    TiXmlAttribute(const char* name, const char* value);
    char pad0[0x14];
    TiXmlString name;
    char pad1[0x4];
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
    TiXmlAttribute* Next();
};
class TiXmlAttributeSet {
public:
    void Remove(TiXmlAttribute* attribute);
    TiXmlAttribute* Find(const TiXmlString& name) const;
    TiXmlAttribute sentinel;
};
}
