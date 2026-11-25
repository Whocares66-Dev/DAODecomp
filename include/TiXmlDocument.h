#pragma once
// Drafted by tools/gen_headers.py for TiXmlDocument: verify and fix; every line is from what matched files prove.
#include "TiXml.h"
#include "TiXmlParsingData.h"
#include "TiXmlString.h"
#include <stddef.h>
class TiXmlParsingData;
namespace NXU { class TiXmlDocument; }

class TiXmlDocument : public TiXmlNode {
public:
    virtual ~TiXmlDocument();  // override slot 0, 0x004980F0
    // virtual void Print(FILE* cfile, int depth) const;  // override slot 1, 0x004B5710 (signature not declarable here)
    virtual const char* Parse(const char* text, void* prevData, int encoding);  // override slot 2, 0x004B7EF0
    virtual void vf0C();  // override slot 3, 0x0079AF30
    virtual void vf10();  // override slot 4, 0x0079AF30
    virtual NXU::TiXmlDocument* Clone();  // override slot 15, 0x004B6460
    virtual void Accept();  // override slot 16, 0x004B5750
    // bool LoadFile(FILE* file, int encoding);  // 0x004B61D0 (signature not declarable here)
    void SetError(int err, const char* loc, TiXmlParsingData* data, int enc);  // 0x004B7410
    // void * TiXmlDocument();  // 0x004B6090 (signature not declarable here)
    // void * TiXmlDocument(const char *documentName);  // 0x004B6120 (signature not declarable here)

    bool error;  // +0x2C
    char pad_002D[0x3];  // +0x2D nothing proves a field here
    int errorId;  // +0x30
    TiXmlString str;  // +0x34
    int unk38;  // +0x38
    TiXmlCursor errorLocation;  // +0x3C structs.csv
    bool unk44;  // +0x44
};
typedef char TiXmlDocument_off_error[offsetof(TiXmlDocument, error) == 0x2C ? 1 : -1];
typedef char TiXmlDocument_off_errorId[offsetof(TiXmlDocument, errorId) == 0x30 ? 1 : -1];
typedef char TiXmlDocument_off_str[offsetof(TiXmlDocument, str) == 0x34 ? 1 : -1];
typedef char TiXmlDocument_off_unk38[offsetof(TiXmlDocument, unk38) == 0x38 ? 1 : -1];
typedef char TiXmlDocument_off_errorLocation[offsetof(TiXmlDocument, errorLocation) == 0x3C ? 1 : -1];
typedef char TiXmlDocument_off_unk44[offsetof(TiXmlDocument, unk44) == 0x44 ? 1 : -1];
