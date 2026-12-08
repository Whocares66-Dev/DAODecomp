#pragma once
#include <stddef.h>
#include "ECResMan/ResourceSource.h"
namespace ECBase { class ECString; }
namespace Multithreading { class Task; }

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{
// sizeof 0xC4 (proven-class-sizes: operator new at the creators).
class DirectorySource : public ResourceSource
{
  public:
    virtual ~DirectorySource(); // 0x004CF110 (slot 0: scalar deleting destructor
                                // at 0x004CF500)
    virtual bool RequestRead(Resource *resource, unsigned int a, Multithreading::Task * b,
                             bool wait);             // slot 1, 0x004CEC00
    virtual Resource *Find(ECBase::ECString *name);                  // slot 2, 0x004CF010
    virtual bool Empty(bool a, bool b);              // slot 3, 0x004CFDD0
    virtual bool Add(ECBase::ECString *name, unsigned int size); // slot 4, 0x004D01E0
    virtual bool ListNames(NameList *names, ECBase::ECString *type, unsigned char loaded,
                           unsigned int unread); // slot 5, 0x004CED00
    virtual bool Decrypt(unsigned char *bytes,
                         unsigned int size); // slot 6, folded with
                                             // Stub::ReturnTrue_8 at 0x00821560
    virtual int GetSortRank();               // slot 8, 0x004CF1B0
    virtual bool Remove(ECBase::ECString *name);         // new slot 9, 0x004CF0C0

    DirectorySource(const ECBase::ECString &name, unsigned char subfolders, int priority,
                    ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch, int baseArg); // 0x004CFC40
    static DirectorySource *__stdcall CreateLoose(const ECBase::ECString &name, int priority,
                                                  ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch,
                                                  int baseArg); // 0x004D00C0
    static DirectorySource *__stdcall CreateTree(const ECBase::ECString &name, int priority,
                                                 ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch,
                                                 int baseArg); // 0x004D0150
    void Reindex(unsigned int unused);                         // 0x004CFD90
    void ReleaseChildren();                                    // 0x004CEDF0
    void Rescan();                                             // 0x004CFB80
    bool Scan(ECBase::ECDynArray<ECBase::ECString> *skip);     // 0x004CF690

    void *pendingChanges;                          // +0x8C: the change buffer FileAccess::PollDirectoryChanges returned
    ECFileAccess::FileAccess *child90;             // +0x90
    ECBase::ECDynArray<ECBase::ECString> children; // +0x94
    ECBase::ECString folder;                       // +0xA4
    unsigned char field0xC0;                       // +0xC0
    unsigned char watchFlag;                       // +0xC1
    char padC2[2];
};
} // namespace ECResMan
typedef char DirectorySource_size[sizeof(ECResMan::DirectorySource) == 0xC4 ? 1 : -1];
typedef char DirectorySource_off[offsetof(ECResMan::DirectorySource, folder) == 0xA4 ? 1 : -1];
