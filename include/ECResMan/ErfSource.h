#pragma once
#include <stddef.h>
#include <vector>
#include "ECResMan/ResourceSource.h"
#include "ECFileAccess/FileAccess.h"
#include "Resource.h"
namespace ECBase
{
class ECString;
}

class CBWCBase;

namespace ECResMan
{
// sizeof 0xD0 (proven-class-sizes; RIMSource's Task base starts at +0xD0).
class ErfSource : public ResourceSource
{
  public:
    virtual ~ErfSource(); // slot 0, 0x004CE250 (scalar deleting)
    virtual bool RequestRead(Resource *resource, unsigned int a, Multithreading::Task *b,
                             bool wait);                           // slot 1, 0x004D0930
    virtual bool Empty(bool a, bool b);                            // slot 3, 0x004D0D70
    virtual bool Add(ECBase::ECString *resource, unsigned int a);  // slot 4
    virtual bool Decrypt(unsigned char *bytes, unsigned int size); // slot 6, 0x004D0790
    virtual void Close();                                          // slot 7, 0x004D0EC0
    virtual int GetSortRank();                                     // slot 8

    ErfSource();                                                                   // 0x004CE190
    ErfSource(const ECBase::ECString *name, unsigned int priority, unsigned int flags); // 0x004D19D0
    static ResourceSource *__stdcall Create(const ECBase::ECString *name, int priority,
                                            ECBase::ECDynArray<ECBase::ECString> *skip, int watch,
                                            int flags); // 0x004D1B00
    bool ReadDirectory(unsigned int count,
                       ECBase::ECString *entries); // 0x004D1040
    bool LoadDirectory();                          // 0x004D16B0
    bool OpenFile();                               // 0x004D0800
    bool ReadHeader(unsigned int *outCount, unsigned int *outUnused,
                    unsigned short *outFlags);           // 0x004D03D0
    bool SetKeyFromPassword(ECBase::ECString *password); // 0x004D09D0

    int formatVersion;          // +0x8C: 0 = ERF V2.0, 1 = ERF V2.2 (selects the directory row layout)
    int erfFlags;               // +0x90: V2.2 header flags; bits 4-7 select the cipher (0x10 XOR, 0x20 Blowfish)
    int id;                     // +0x94
    unsigned char keyCheck[16]; // +0x98
    CBWCBase *cipher;           // +0xA8
    int unkAC;
    int key0;
    int key1;
    ECFileAccess::FileAccess *file;         // +0xB8
    ECBase::ECDynArray<Resource> resources; // +0xBC
    bool flag;                              // +0xCC
    char padCD[3];
};
} // namespace ECResMan
