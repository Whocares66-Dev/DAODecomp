#pragma once
// The game's own TinyXML base class (global namespace, a second copy beside
// NXU::TiXmlBase 0x008D5xxx). RTTI vftable 0x00AEEA98, three slots read from
// the exe: 0 `scalar deleting destructor' 0x004B5390, 1 and 2 _purecall (Print
// and Parse, pure; TiXmlAttribute fills them with 0x004B6AF0 and 0x004B8430).
// Data: vftable at +0, then row/col/userData at +4/+8/+0xC: TiXmlAttribute's
// constructor (0x004B5960) writes -1, -1, 0 there and its own first member sits
// at +0x10, so the class is 0x10 bytes. The destructor stores the vftable and
// nothing else; no constructor of its own is in the exe. TiXmlNode (TiXml.h)
// still carries these three fields inline and has not been rebased on this
// class.
#include <stdio.h>
#include <stddef.h>
#include "TiXmlString.h"
#include "TiXmlParsingData.h"

class TiXmlBase
{
  public:
    struct Entity
    {
        const char *str;
        unsigned int strLength;
        char chr;
    };
    static Entity entity[5];

    virtual ~TiXmlBase();                                // slot 0, 0x004B5390 (deleting form)
    virtual void Print(FILE *file, int depth) const = 0; // slot 1
    virtual const char *Parse(const char *p, TiXmlParsingData *data,
                              TiXmlEncoding encoding) = 0; // slot 2

    static void EncodeString(const TiXmlString &str,
                             TiXmlString *outString); // 0x004B5AA0
    static int IsWhiteSpace(unsigned char c);         // 0x004B70F0
    static const char *ReadName(const char *p, TiXmlString *name,
                                int encoding); // 0x004B7380
    static const char *GetChar(const char *p, char *value, int *length,
                               int encoding); // 0x004B7C90
    static const char *ReadText(const char *p, TiXmlString *text, bool trimWhiteSpace, const char *endTag,
                                bool caseInsensitive, int encoding); // 0x004B7D20
    static void ConvertUTF32ToUTF8(unsigned long input, char *output,
                                   int *length);                    // 0x008DE1C0
    static const char *SkipWhiteSpace(const char *p, int encoding); // 0x008DE4E0

    int row;        // +0x04
    int col;        // +0x08
    void *userData; // +0x0C
};
typedef char TiXmlBase_off_row[offsetof(TiXmlBase, row) == 0x4 ? 1 : -1];
typedef char TiXmlBase_off_col[offsetof(TiXmlBase, col) == 0x8 ? 1 : -1];
typedef char TiXmlBase_off_userData[offsetof(TiXmlBase, userData) == 0xC ? 1 : -1];
typedef char TiXmlBase_size[sizeof(TiXmlBase) == 0x10 ? 1 : -1];
