#pragma once
// The game's own TinyXML attribute list (global namespace): a circular doubly linked list whose only member is an
// embedded TiXmlAttribute used as the sentinel (0x24 bytes: the constructor 0x004B6A30 stores the TiXmlAttribute
// vftable 0x00AEEAC4, row/col -1, userData 0, both strings the empty representation, and prev/next pointing at itself).
// No RTTI. The destructor 0x004B6A60 is a jump to the attribute's destructor body 0x004B5A20.
#include "TiXmlAttribute.h"

class TiXmlAttributeSet {
public:
    TiXmlAttributeSet();                                  // 0x004B6A30
    ~TiXmlAttributeSet();                                 // 0x004B6A60
    void Add(TiXmlAttribute* addMe);                      // 0x004B58D0
    TiXmlAttribute* Find(const char* name) const;         // 0x004B58F0

    TiXmlAttribute sentinel;                              // +0x00
};
typedef char TiXmlAttributeSet_size[sizeof(TiXmlAttributeSet) == 0x24 ? 1 : -1];
