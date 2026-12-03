#pragma once
// The game's TinyXML comment node (global namespace). Size 0x2C: the
// allocations before its constructor (0x004B6B30, one site) push 44. Bases from
// RTTI: TiXmlNode. Vftable 0x00AEEB64: slot 0 deleting destructor 0x004B6B50,
// slot 1 Print and slot 2 Parse override TiXmlNode::Print/Parse, slots 3..6 are
// the shared 0x004137B0/0x0079AF30 stubs of TiXmlNode, slots 7..14 are the
// To<Kind> stubs (const and non-const pairs: 0x004137B0 ReturnZero, the class's
// own pair 0x0079AF30 ReturnThis), slot 15 Clone 0x004B6F70, slot 16 Accept
// 0x004B57E0.
#include "TiXml.h"
#include "TiXmlString.h"
#include <stddef.h>

class TiXmlComment : public TiXmlNode
{
  public:
    virtual ~TiXmlComment(); // slot 0, 0x004B6B50
    virtual void Print(FILE *cfile, int depth) const; // slot 1
    virtual const char *Parse(const char *text, TiXmlParsingData *prevData,
                              TiXmlEncoding encoding); // slot 2
    virtual void vf1C();                     // slot 7
    virtual void vf20();                     // slot 8
    virtual void vf24();                     // slot 9
    virtual void vf28();                     // slot 10
    virtual void vf2C();                     // slot 11
    virtual void vf30();                     // slot 12
    virtual void vf34();                     // slot 13
    virtual void vf38();                     // slot 14
    virtual TiXmlNode *Clone() const; // slot 15, 0x004B6F70
    virtual bool Accept(TiXmlVisitor *visitor) const; // slot 16, 0x004B57E0
};
typedef char TiXmlComment_size[sizeof(TiXmlComment) == 0x2C ? 1 : -1];
