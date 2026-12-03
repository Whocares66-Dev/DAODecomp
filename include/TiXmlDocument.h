#pragma once
// The game's TinyXML document node (global namespace). RTTI:
// TiXmlDocument::typeinfo 0x00BF3254, vftable 0x00AEC36C (COL 0x00B5DBD8), 17
// slots, read from the exe:
//    0 0x004980F0 `scalar deleting destructor' (body 0x004980C0)   9 0x004137B0
//    Stub::ReturnZero 1 0x004B5710 TiXmlDocument::Print 10 0x004137B0
//    Stub::ReturnZero 2 0x004B7EF0 TiXmlDocument::Parse 11 0x004137B0
//    Stub::ReturnZero 3 0x0079AF30 Stub::ReturnThis 12 0x004137B0
//    Stub::ReturnZero 4 0x0079AF30 Stub::ReturnThis 13 0x004137B0
//    Stub::ReturnZero 5 0x004137B0 Stub::ReturnZero 14 0x004137B0
//    Stub::ReturnZero 6 0x004137B0 Stub::ReturnZero 15 0x004B6460
//    TiXmlDocument::Clone 7 0x004137B0 Stub::ReturnZero 16 0x004B5750
//    TiXmlDocument::Accept 8 0x004137B0 Stub::ReturnZero
// The exe's stubs are folded bodies shared with other classes, so slots 3..14
// keep their slot names (vfNN); what each would be in the TinyXML source
// (ToDocument, ToElement, ToComment ...) is not shown by the exe and is not
// claimed. TiXmlNode (TiXml.h) declares slots 0..6, so this class adds
// slots 7..16 and overrides slots 0..6.
//
// Size 0x48: `push 0x48; call 0x00413660` in Clone (0x004B6460 at 0x004B6485),
// the constructor 0x004B6090 called at 0x004B64A1. Members from the constructor
// 0x004B6090: +0x2C byte 0 (error), +0x30 dword 0 (errorId), +0x34 the
// TiXmlString (its null representation 0x00C2B574 stored, then assign
// 0x004B51E0), +0x38 dword 4, +0x3C/+0x40 dwords -1 then 0 (the TiXmlCursor),
// +0x44 byte 0.
#include "TiXml.h"
#include "TiXmlParsingData.h"
#include "TiXmlString.h"
#include <stddef.h>
#include <stdio.h>

class TiXmlDocument : public TiXmlNode
{
  public:
    TiXmlDocument();                         // 0x004B6090
    TiXmlDocument(const char *documentName); // 0x004B6120
    virtual ~TiXmlDocument();                // slot 0, 0x004980F0 (body 0x004980C0)
    virtual void Print(FILE *cfile, int depth) const; // slot 1 override, TiXmlDocument::Print 0x004B5710
    virtual const char *Parse(const char *text, TiXmlParsingData *prevData,
                              TiXmlEncoding encoding); // slot 2 override, TiXmlDocument::Parse 0x004B7EF0
    virtual void vf1C();                     // slot 7
    virtual void vf20();                     // slot 8
    virtual void vf24();                     // slot 9
    virtual void vf28();                     // slot 10
    virtual void vf2C();                     // slot 11
    virtual void vf30();                     // slot 12
    virtual void vf34();                     // slot 13
    virtual void vf38();                     // slot 14
  protected:
    virtual TiXmlNode *Clone() const; // slot 15, 0x004B6460
  public:
    virtual bool Accept(TiXmlVisitor *visitor) const; // slot 16, 0x004B5750

    bool LoadFile(FILE *file, TiXmlEncoding encoding); // 0x004B61D0
    bool SaveFile(const char *filename) const; // 0x004B63B0
    bool SaveFile(FILE *fp) const;             // 0x004B56B0
    void SetError(int err, const char *loc, TiXmlParsingData *data,
                  int enc); // 0x004B7410

    bool error;                // +0x2C
    int errorId;               // +0x30
    TiXmlString str;           // +0x34
    int unk38;                 // +0x38
    TiXmlCursor errorLocation; // +0x3C
    bool unk44;                // +0x44
};
typedef char TiXmlDocument_off_error[offsetof(TiXmlDocument, error) == 0x2C ? 1 : -1];
typedef char TiXmlDocument_off_errorId[offsetof(TiXmlDocument, errorId) == 0x30 ? 1 : -1];
typedef char TiXmlDocument_off_str[offsetof(TiXmlDocument, str) == 0x34 ? 1 : -1];
typedef char TiXmlDocument_off_unk38[offsetof(TiXmlDocument, unk38) == 0x38 ? 1 : -1];
typedef char TiXmlDocument_off_errorLocation[offsetof(TiXmlDocument, errorLocation) == 0x3C ? 1 : -1];
typedef char TiXmlDocument_off_unk44[offsetof(TiXmlDocument, unk44) == 0x44 ? 1 : -1];
typedef char TiXmlDocument_size[sizeof(TiXmlDocument) == 0x48 ? 1 : -1];
