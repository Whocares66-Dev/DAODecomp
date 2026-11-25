#pragma once
#include <stddef.h>
#include "ECResMan/ResourceSource.h"

namespace ECResMan {
// sizeof 0xC4 (proven-class-sizes: operator new at the creators).
class DirectorySource : public ResourceSource {
public:
    virtual ~DirectorySource();  // slot 0, 0x004CF500 (scalar deleting)
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool wait);  // slot 1
    virtual void* Find(void* name);  // slot 2, 0x004CF010
    virtual bool Empty(bool a, bool b);  // slot 3
    virtual bool Add(void* name, unsigned int size);  // slot 4
    virtual bool ListNames(NameList* names, String* type, unsigned char loaded, unsigned int unread);  // slot 5, 0x004CED00
    virtual int GetSortRank();  // slot 8, 0x004CF1B0
    virtual bool Remove(void* name);  // new slot 9, 0x004CF0C0

    DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg);  // 0x004CFC40
    static void* __stdcall CreateLoose(void* name, int priority, void* skip, unsigned char watch, int baseArg);  // 0x004D00C0
    static void* __stdcall CreateTree(void* name, int priority, void* skip, unsigned char watch, int baseArg);  // 0x004D0150
    void Reindex(unsigned int unused);  // 0x004CFD90
    void ReleaseChildren();  // 0x004CEDF0
    void Rescan();  // 0x004CFB80
    bool Scan(ECBase::ECDynArray<ECBase::ECString>* skip);  // 0x004CF690

    char pad8C[4];
    ResourceSource* child90;  // +0x90
    char pad94[4];
    void* first98;  // +0x98 (DirEntry*)
    void* last9C;  // +0x9C
    char padA0[4];
    ECBase::ECString folder;  // +0xA4
    unsigned char field0xC0;  // +0xC0
    unsigned char watchFlag;  // +0xC1
    char padC2[2];
};
}
typedef char DirectorySource_size[sizeof(ECResMan::DirectorySource) == 0xC4 ? 1 : -1];
typedef char DirectorySource_off[offsetof(ECResMan::DirectorySource, folder) == 0xA4 ? 1 : -1];
