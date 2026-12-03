#pragma once
// The game's own TinyXML attribute (global namespace). Bases from RTTI:
// TiXmlBase. Vftable 0x00AEEAC4, three slots: 0 deleting destructor 0x004B6B10
// (body 0x004B5A20), 1 Print 0x004B6AF0, 2 Parse 0x004B8430. Size 0x24: the one
// allocation (`push 0x24` before the constructor 0x004B5960, in 0x004B5E4D and
// again at 0x004B81DF). Members from the constructor and destructor: +0x10 a
// pointer set to 0, +0x14 and +0x18 the TiXmlStrings (the constructor assigns
// them from its two arguments, the destructor frees both), +0x1C/+0x20 the list
// links (TiXmlAttributeSet's sentinel points them at itself).
#include "TiXmlBase.h"
#include "TiXmlString.h"
#include <stddef.h>

class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlAttribute(const char *name, const char *value); // 0x004B5960
    virtual ~TiXmlAttribute();                           // slot 0, body 0x004B5A20
    virtual void Print(FILE *file, int depth) const;     // slot 1, 0x004B6AF0
    virtual const char *Parse(const char *p, TiXmlParsingData *data,
                              TiXmlEncoding encoding); // slot 2, 0x004B8430

    void Print(FILE *file, int depth,
               TiXmlString *str) const; // 0x004B64F0 (the body behind slot 1)
    void SetValue(const char *value);   // 0x004B53B0 (assigns the string at +0x18)

    void *unk10;          // +0x10
    TiXmlString name;     // +0x14
    TiXmlString value;    // +0x18
    TiXmlAttribute *prev; // +0x1C
    TiXmlAttribute *next; // +0x20
};
typedef char TiXmlAttribute_off_name[offsetof(TiXmlAttribute, name) == 0x14 ? 1 : -1];
typedef char TiXmlAttribute_off_value[offsetof(TiXmlAttribute, value) == 0x18 ? 1 : -1];
typedef char TiXmlAttribute_off_prev[offsetof(TiXmlAttribute, prev) == 0x1C ? 1 : -1];
typedef char TiXmlAttribute_off_next[offsetof(TiXmlAttribute, next) == 0x20 ? 1 : -1];
typedef char TiXmlAttribute_size[sizeof(TiXmlAttribute) == 0x24 ? 1 : -1];
