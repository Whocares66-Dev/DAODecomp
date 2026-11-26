#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

template<> std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}

namespace ECFileAccess {
bool __cdecl FindAllFiles(ECBase::ECString* dir, ECBase::ECList<DirectoryEntry>* outList, void* filter);
bool __cdecl RemoveDirectory(ECBase::ECString* path);
bool __cdecl DeleteFile(const ECBase::ECString* path) throw();
bool __cdecl DeleteTree(const ECBase::ECString* path, bool a, bool b, bool c, bool d);
}

// FUNCTION: 0x004C9B10
bool __cdecl ECFileAccess::DeleteTree(const ECBase::ECString* path, bool a, bool b, bool c, bool d)
{
    ECBase::ECString unused;
    bool ok = true;
    ECBase::ECList<DirectoryEntry> list((DirectoryEntry()));
    ECBase::ECList<DirectoryEntry>::Cursor it;
    DirectoryEntry entry;
    ECBase::ECString dir(*path);
    if (dir.Right(1) != L"\\")
        dir.append(L"\\");
    FindAllFiles(&dir, &list, 0);
    entry = *list.front(&it);
    while (it.second == true && ok == true) {
        if (entry.unk2C == true) {
            if (c || d)
                ok = DeleteTree(&(dir + entry.name), c, d, c, d);
        } else if (a) {
            ok = DeleteFile(&(dir + entry.name));
        }
        entry = *list.GetNext(&it);
    }
    if (b && ok == true)
        ok = RemoveDirectory(&dir);
    return ok;
}
