#pragma once
#include <stddef.h>
#include <vector>
#include "ECResMan/ResourceSource.h"
#include "ECFileAccess/FileAccess.h"
#include "Resource.h"
namespace ECBase { class ECString; }

class CBWCBase;

namespace ECResMan
{
// sizeof 0xD0 (proven-class-sizes; RIMSource's Task base starts at +0xD0).
class ErfSource : public ResourceSource
{
  public:
    virtual ~ErfSource(); // slot 0, 0x004CE250 (scalar deleting)
    virtual bool RequestRead(Resource *resource, unsigned int a, Multithreading::Task * b,
                             bool wait);                  // slot 1, 0x004D0930
    virtual bool Empty(bool a, bool b);                   // slot 3, 0x004D0D70
    virtual bool Add(ECBase::ECString *resource, unsigned int a);     // slot 4
    virtual bool Decrypt(unsigned char *bytes, unsigned int size); // slot 6, 0x004D0790
    virtual void Close();                                 // slot 7, 0x004D0EC0
    virtual int GetSortRank();                            // slot 8

    ErfSource();                                                 // 0x004CE190
    ErfSource(ECBase::ECString *name, unsigned int arg2, unsigned int arg3); // 0x004D19D0
    static void *__stdcall Create(ECBase::ECString *a, void *b, void *c, void *d,
                                  void *e); // 0x004D1B00
    bool ReadDirectory(unsigned int count,
                       ECBase::ECString *entries); // 0x004D1040
    bool LoadDirectory();                          // 0x004D16B0
    bool OpenFile();                               // 0x004D0800
    bool ReadHeader(unsigned int *outCount, unsigned int *outUnused,
                    unsigned short *outFlags); // 0x004D03D0
    bool SetKeyFromPassword(ECBase::ECString *password);   // 0x004D09D0

    int unk8C;
    int unk90;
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
typedef char ErfSource_size[sizeof(ECResMan::ErfSource) == 0xD0 ? 1 : -1];
typedef char ErfSource_file[offsetof(ECResMan::ErfSource, file) == 0xB8 ? 1 : -1];
