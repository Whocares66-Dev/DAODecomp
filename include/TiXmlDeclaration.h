#pragma once
// The game's TinyXML declaration node (<?xml ...?>) (global namespace). Size
// 0x38 (vftable 18 slots): the allocations before its constructor (0x004B67A0
// (version, encoding, standalone), 0x004B6C30 (empty), one site) push 56. Bases
// from RTTI: TiXmlNode. Vftable 0x00AEEBBC: slot 0 deleting destructor
// 0x004B6D00, slot 1 Print and slot 2 Parse override TiXmlNode::Print/Parse,
// slots 3..6 are the shared 0x004137B0/0x0079AF30 stubs of TiXmlNode,
// slots 7..14 are the To<Kind> stubs (const and non-const pairs: 0x004137B0
// ReturnZero, the class's own pair 0x0079AF30 ReturnThis), slot 15 Clone
// 0x004B7040, slot 16 Accept 0x004B5840.
#include "TiXml.h"
#include "TiXmlString.h"
#include <stddef.h>

class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlDeclaration(const char *version, const char *encoding,
                     const char *standalone); // 0x004B67A0
    virtual ~TiXmlDeclaration();              // slot 0, 0x004B6D00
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
    virtual TiXmlNode *Clone() const; // slot 15, 0x004B7040
    virtual bool Accept(TiXmlVisitor *visitor) const; // slot 16, 0x004B5840
    virtual void Print(FILE *cfile, int depth, TiXmlString *str) const; // slot 17, 0x004B6890, library name TiXmlDeclaration::Print (the
                                             // string-output overload; cl groups a declared overload with slot 1,
                                             // so it keeps a vfNN name)
    void CopyTo(TiXmlDeclaration *target);   // 0x004B69E0
    TiXmlString version;                     // +0x2C (ctors 0x004B67A0 and 0x004B6C30 point all three
                                             // at the empty rep 0x00C2B574)
    TiXmlString encoding;                    // +0x30
    TiXmlString standalone;                  // +0x34
};
typedef char TiXmlDeclaration_off_version[offsetof(TiXmlDeclaration, version) == 0x2C ? 1 : -1];
typedef char TiXmlDeclaration_off_standalone[offsetof(TiXmlDeclaration, standalone) == 0x34 ? 1 : -1];
typedef char TiXmlDeclaration_size[sizeof(TiXmlDeclaration) == 0x38 ? 1 : -1];
