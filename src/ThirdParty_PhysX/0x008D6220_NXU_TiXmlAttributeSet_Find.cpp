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

inline bool operator==(const TiXmlString& a, const TiXmlString& b)
{
    return a.rep_->size == b.rep_->size && strcmp(a.rep_->data, b.rep_->data) == 0;
}

class TiXmlAttribute {
public:
    char pad0[0x14];
    TiXmlString name;
    char pad1[0x8];
    TiXmlAttribute* next;
};

class TiXmlAttributeSet {
public:
    char pad0[0x20];
    TiXmlAttribute* first;
    TiXmlAttribute* Find(const TiXmlString& name) const;
};

}

// FUNCTION: 0x008D6220
NXU::TiXmlAttribute* NXU::TiXmlAttributeSet::Find(const TiXmlString& name) const
{
    for (TiXmlAttribute* node = first; node != (const TiXmlAttribute*)this; node = node->next) {
        if (node->name == name) {
            return node;
        }
    }
    return 0;
}
