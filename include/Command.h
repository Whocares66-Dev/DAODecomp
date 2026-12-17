#pragma once
#include "CRules.h"
#include "Gff4/TypeWord.h"
#include "CDataArrays.h"
#include "Gff4/BlockRef.h"
#include <string.h>

// Strings are declared, not defined, here: the header holds no string members,
// and its includers take ECBase/ECString.h and LocString.h themselves where
// they use them.
namespace ECBase
{
class ECString;
}
class LocString;
class CResGFF; // CResGFF.h: the units that read or write a command's fields
               // include it
namespace Gff4
{
class RootedFile;
class Template;
} // namespace Gff4
class Command
{
  public:
    Command();
    Command(const Command &source);
    Command &operator=(const Command &source);
    ~Command();
    void SetSequence(unsigned short sequence);
    void SetType(unsigned char t);
    int operator==(const Command &other) const;
    int RespectsHoldPosition();
    int Write(CResGFF *gff, unsigned int *parentStruct, Gff4::BlockRef &structRef);
    ECBase::ECString GetIconName();
    LocString GetDisplayName();
    int Read(CResGFF *dataNode, unsigned int *key, Gff4::BlockRef &gffStruct);
    static int __cdecl BuildSaveTemplate(Gff4::RootedFile *builder);
    unsigned short sequence;
    unsigned char type; // +0x2
    unsigned char unk3; // +0x3
    CDataArrays *data;  // +0x4
    int signalComplete; // +0x8
    int isStatic;       // +0xC
    int playerIssued;   // +0x10
};
