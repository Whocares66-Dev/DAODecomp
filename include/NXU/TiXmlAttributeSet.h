#pragma once
#include <string.h>

namespace NXU {
struct TiXmlStringRep {
    unsigned size;
    unsigned capacity;
    char data[4];
};
class TiXmlString {
public:
    TiXmlStringRep* rep_;
};
class TiXmlAttribute {
public:
    char pad0[0x14];
    TiXmlString name;
    char pad1[0x4];
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
};
class TiXmlAttributeSet {
public:
    void Remove(TiXmlAttribute* attribute);
    TiXmlAttribute* Find(const TiXmlString& name) const;
    union {
        TiXmlAttribute sentinel;
        struct {
            char pad0[0x20];
            TiXmlAttribute* first;
        };
    };
};
}
