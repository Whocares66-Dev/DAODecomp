#pragma once
// The game's TinyXML document node (global namespace; 0x004B6090 constructors, 0x004B61D0 LoadFile, 0x004B7410
// SetError, 0x004B7EF0 Parse). Slots 0..6 are TiXmlNode's (slot 1 Print, slot 2 Parse, slots 3 and 4 shared
// 0x0079AF30 stubs); slots 7..16 are the document's own, Clone at 15 (0x004B6460) and Accept at 16 (0x004B5750).
#include "TiXml.h"
#include "TiXmlParsingData.h"
#include "TiXmlString.h"
#include <stddef.h>

class TiXmlDocument : public TiXmlNode {
public:
    virtual ~TiXmlDocument();  // slot 0, 0x004980F0
    // slots 1..4 (0x004B5710 Print, 0x004B7EF0 Parse, 0x0079AF30 x2) override TiXmlNode::vf04..vf10
    virtual void vf1C();  // slot 7
    virtual void vf20();  // slot 8
    virtual void vf24();  // slot 9
    virtual void vf28();  // slot 10
    virtual void vf2C();  // slot 11
    virtual void vf30();  // slot 12
    virtual void vf34();  // slot 13
    virtual void vf38();  // slot 14
    virtual TiXmlNode* Clone();  // slot 15, 0x004B6460
    virtual void Accept();  // slot 16, 0x004B5750

    void SetError(int err, const char* loc, TiXmlParsingData* data, int enc);  // 0x004B7410

    bool error;  // +0x2C
    char pad_002D[0x3];  // +0x2D nothing proves a field here
    int errorId;  // +0x30
    TiXmlString str;  // +0x34
    int unk38;  // +0x38
    TiXmlCursor errorLocation;  // +0x3C
    bool unk44;  // +0x44
};
typedef char TiXmlDocument_off_error[offsetof(TiXmlDocument, error) == 0x2C ? 1 : -1];
typedef char TiXmlDocument_off_errorId[offsetof(TiXmlDocument, errorId) == 0x30 ? 1 : -1];
typedef char TiXmlDocument_off_str[offsetof(TiXmlDocument, str) == 0x34 ? 1 : -1];
typedef char TiXmlDocument_off_unk38[offsetof(TiXmlDocument, unk38) == 0x38 ? 1 : -1];
typedef char TiXmlDocument_off_errorLocation[offsetof(TiXmlDocument, errorLocation) == 0x3C ? 1 : -1];
typedef char TiXmlDocument_off_unk44[offsetof(TiXmlDocument, unk44) == 0x44 ? 1 : -1];
