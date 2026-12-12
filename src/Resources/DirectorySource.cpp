// The original translation unit of the object 0x004CEC00..0x004D03D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ReadRequestTask.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Resource.h"
#include "ECBase/ECListDirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/TypeList.h"
#include "dao_vc8_intrin.h"
#include "ECResMan.h"
#include "ECResMan/ResourceSource.h"

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

namespace ECFileAccess
{
bool __cdecl FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

}

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF044C;

extern const unsigned int DAT_00AF0458;

namespace ECResMan
{

static __forceinline ECBase::ECString *const &NextKey(ResourceMap &map, ResourceMap::Cursor &pos)
{
    ResourceMap::Cursor old(pos.first, pos.second);
    if (pos.second)
    {
        map.Next(pos);
        return old.first->first;
    }
    return map.defaultKey;
}

static inline bool FolderEndsWith(ECBase::ECString &folder, const ECBase::ECString &suffix)
{
    return folder.EndsWith(&suffix, 1);
}

} // namespace ECResMan

// FUNCTION: 0x004CEB90
void Resource::SetName(ECBase::ECString *n)
{
    name = n->ToLowerAscii();
}

// From src/Resources/0x004CEC00_ECResMan_DirectorySource_RequestRead.cpp
// FUNCTION: 0x004CEC00
bool ECResMan::DirectorySource::RequestRead(Resource *resource, unsigned int queuePriority,
                                            Multithreading::Task *waiter, bool wait)
{
    bool result = false;
    const bool locked = Lock(false);
    if (locked)
    {
        if (resource != 0)
        {
            ECBase::ECString path = folder + resource->name;
            if (!closed && open)
            {
                Multithreading::Task *task = ReadRequestTask::CreateForPath(&path, queuePriority, 0, waiter);
                ECResMan::ReadRequest *req = resource->GetReadRequest();
                if (wait)
                {
                    task->statusTask = req;
                    task->Execute(0.0f);
                    result = true;
                }
                else
                {
                    Multithreading::ThreadManager::Get()->QueueTask(task, req);
                    result = true;
                }
            }
        }
        Unlock();
    }
    return result;
}

namespace ECResMan
{
// FUNCTION: 0x004CED00
bool DirectorySource::ListNames(NameList *out, const ECBase::ECString &type, unsigned char loaded, bool named)
{
    bool ok = true;
    if (named == true && includeSubfolders == 1)
    {
        const unsigned int count = children.size();
        for (unsigned int i = 0; ok == true && i < count; ++i)
        {
            ok &= Manager()->ListNames(out, children[i], type, loaded, g_emptyString);
        }
    }
    if (ok == true)
    {
        return ResourceSource::ListNames(out, type, loaded, false);
    }
    return ok;
}

// FUNCTION: 0x004CEDF0
void DirectorySource::ReleaseChildren()
{
    const unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        Manager()->ReleaseSource(children[i]);
    }
    Manager()->UnregisterRimsOfSource(this);
}

} // namespace ECResMan

// FUNCTION: 0x004CEEA0
ECFileAccess::DirectoryEntry &ECBase::ECList<ECFileAccess::DirectoryEntry>::ValueOrDefault(Cursor *cursor)
{
    if (cursor->second)
        return *cursor->first;
    return defaultValue;
}

// FUNCTION: 0x004CEF10 ECBase::ECHashMap<ECBase::ECString*,Resource*>::Find
template Resource **ECBase::ECHashMap<ECBase::ECString *, Resource *>::Find(ECBase::ECString *const &key);

// From src/Resources/0x004CEF80_ECResMan_ResourceMap_Remove.cpp
// FUNCTION: 0x004CEF80
void ECResMan::ResourceMap::Remove(ECBase::ECString *const &key)
{
    if (!empty())
    {
        iterator it = find(key);
        if (it != end())
        {
            Resource *p = it->second;
            erase(it);
            delete p;
        }
    }
}

namespace ECResMan
{
// FUNCTION: 0x004CF010
Resource *DirectorySource::Find(ECBase::ECString *name)
{
    ECBase::ECString lowerName;
    name->ToLowerAscii(lowerName);
    Resource *result = *map.Find(&lowerName);
    if (result != 0 && result->markedForRemoval != 0)
    {
        result = 0;
    }
    return result;
}

// FUNCTION: 0x004CF0C0
bool DirectorySource::Remove(ECBase::ECString *name)
{
    bool result = false;
    Resource *entry = Find(name);
    if (entry != 0)
    {
        entry->markedForRemoval = 1;
        if (entry->referenceCount == 0)
        {
            ECBase::ECString *key = name;
            map.Remove(key);
        }
        result = true;
    }
    return result;
}

// FUNCTION: 0x004CF110
DirectorySource::~DirectorySource()
{
    ReleaseChildren();
    if (watcher != 0)
    {
        delete watcher;
        watcher = 0;
    }
}

// FUNCTION: 0x004CF1B0
inline int DirectorySource::GetSortRank()
{
    return includeSubfolders != 0;
}

// FUNCTION: 0x004CF690
bool DirectorySource::Scan(ECBase::ECDynArray<ECBase::ECString> *skip)
{
    bool result = false;
    ResMan *manager = Manager();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files;
    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor pos;
    ECFileAccess::DirectoryEntry item;
    unsigned int count = 0;
    if (skip)
    {
        count = skip->InlineSize();
    }
    if (Lock(false))
    {
        if (ECFileAccess::FindAllFiles(&folder, &files, false))
        {
            open = true;
            item = *files.front(&pos);
            while (pos.second == true)
            {
                bool skipped = false;
                if (count > 0)
                {
                    unsigned int dot = item.name.rfind(L'.');
                    for (unsigned int i = 0; i < count && skipped == false; ++i)
                    {
                        skipped = item.name.PrefixEqualsNoCase(&(*skip)[i], dot);
                    }
                }
                if (!skipped)
                {
                    if (item.isDirectory == 1)
                    {
                        if (includeSubfolders == 1)
                        {
                            ECBase::ECString path = name + item.name + L"\\";
                            if (manager->AddSource(&path, 1, priority, 0, 0, watchFlag, 0))
                            {
                                result = true;
                                children.push_back(path);
                            }
                        }
                    }
                    else if (item.name.EndsWithNoCase(L".erf", 4) == true)
                    {
                        if (includeSubfolders == 1)
                        {
                            ECBase::ECString path = name + item.name;
                            if (manager->AddSource(&path, 3, priority, 0, 0, 0, 0))
                            {
                                result = true;
                                children.push_back(path);
                            }
                        }
                    }
                    else if (item.name.EndsWithNoCase(L".rim", 4) == true)
                    {
                        if (includeSubfolders == 1)
                        {
                            unsigned int bytes = item.fileSize;
                            unsigned int rank = priority;
                            manager->RegisterRim(this, &item.name, rank, bytes);
                            result = true;
                        }
                    }
                    else
                    {
                        if (Add(&item.name, item.fileSize))
                        {
                            result = true;
                        }
                        manager->NotifyResourceChanged(&item.name);
                    }
                }
                item = *files.GetNext(&pos);
            }
            if (watchFlag)
            {
                watcher = new ECFileAccess::FileAccess(folder, DAT_00AF044C, DAT_00AF0458, 2);
                if (watcher)
                {
                    if (watcher->handle != INVALID_HANDLE_VALUE)
                    {
                        result = true;
                        watcher->BeginDirectoryWatch(0x1000);
                    }
                    else
                    {
                        delete watcher;
                        watcher = 0;
                        open = false;
                    }
                }
                else
                {
                    open = false;
                }
            }
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004CFB80
void DirectorySource::Rescan()
{
    ReleaseChildren();
    if (!map.empty())
    {
        ResourceMap::Cursor pos(map.begin(), true);
        do
        {
            ECBase::ECString *name = NextKey(map, pos);
            Manager()->NotifyResourceChanged(name);
            Remove(name);
        } while (pos.second);
    }
    Scan(0);
}

// FUNCTION: 0x004CFC40
DirectorySource::DirectorySource(const ECBase::ECString &name, unsigned char subfolders, int priority,
                                 ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch, unsigned char flag)
    : ResourceSource(name, priority, flag), children(0)
{
    pendingChanges = 0;
    watcher = 0;
    includeSubfolders = subfolders;
    watchFlag = watch;
    open = false;
    this->priority = priority;
    closed = false;
    if (!this->name.empty())
    {
        folder = ECFileAccess::Aliases::Get()->Path(name);
        if (FolderEndsWith(folder, L"\\") != true)
        {
            folder.append(L"\\");
        }
        open = Scan(skip);
    }
}

// FUNCTION: 0x004CFD90
void DirectorySource::Reindex(unsigned int unused)
{
    if (pendingChanges != 0)
    {
        Manager()->UnindexSourceByType(this);
        Rescan();
        Manager()->IndexSourceByType(this);
    }
    pendingChanges = 0;
}

// FUNCTION: 0x004CFDD0
bool DirectorySource::Empty(bool skipDiscovery, bool sweepAll)
{
    bool result = true;
    const bool isOpen = open;
    if (isOpen)
    {
        if (sweepAll == true && watchFlag == true)
        {
            if (Lock(true))
            {
                unsigned int changes = 0;
                if (watcher)
                {
                    pendingChanges = watcher->PollDirectoryChanges(&changes);
                    if (pendingChanges)
                        Reindex(changes);
                }
                if (!skipDiscovery)
                {
                    pendingChanges = watcher->PollDirectoryChanges(&changes);
                    if (pendingChanges)
                        Reindex(changes);
                    if (includeSubfolders == true)
                    {
                        ECBase::ECList<ECFileAccess::DirectoryEntry> files;
                        if (ECFileAccess::FindAllFiles(&folder, &files, false) == true)
                        {
                            ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor cursor;
                            files.front(&cursor);
                            while (cursor.second)
                            {
                                if (files.ValueOrDefault(&cursor).isDirectory == true)
                                {
                                    ECBase::ECString path = name + files.ValueOrDefault(&cursor).name;
                                    path.append(L"\\");
                                    if (!children.Contains(path))
                                    {
                                        Manager()->AddSource(&path, 1, priority, 0, 0, 0, 0);
                                        children.push_back(path);
                                    }
                                }
                                files.GetNext(&cursor);
                            }
                        }
                    }
                }
                if (closed)
                    Close();
                Unlock();
            }
        }
    }
    else
    {
        result = open;
    }
    return result;
}

} // namespace ECResMan

// FUNCTION: 0x004D0030 ECBase::ECHashMap<ECBase::ECString*,Resource*>::Insert
template bool ECBase::ECHashMap<ECBase::ECString *, Resource *>::Insert(ECBase::ECString *const &key,
                                                                        Resource *const &value);

// FUNCTION: 0x004D0060
unsigned int ECResMan::TypeList::AddUnique(ECBase::ECString *type)
{
    ResourceType *resourceType = static_cast<ResourceType *>(type);
    const int index = IndexOf(*resourceType);
    if (index != -1)
    {
        return index;
    }
    unsigned int count = InlineSize();
    push_back(*resourceType);
    return count;
}

namespace ECResMan
{
// FUNCTION: 0x004D00C0
DirectorySource *__stdcall DirectorySource::CreateLoose(const ECBase::ECString &name, int priority,
                                                        ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch,
                                                        int baseArg)
{
    return new DirectorySource(name, 0, priority, 0, watch, baseArg);
}

// FUNCTION: 0x004D0150
DirectorySource *__stdcall DirectorySource::CreateTree(const ECBase::ECString &name, int priority,
                                                       ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch,
                                                       int baseArg)
{
    return new DirectorySource(name, 1, priority, skip, watch, baseArg);
}

// FUNCTION: 0x004D01E0
bool DirectorySource::Add(ECBase::ECString *resName, unsigned int size)
{
    if (!IsValidResourceName(*resName, false))
    {
        return false;
    }
    unsigned int fileSize = size;
    bool result = false;
    if (!closed && open)
    {
        if (fileSize == 0)
        {
            ECFileAccess::FileAccess file(folder + *resName, DAT_00AF0444, DAT_00AF0458, 2);
            if (file.handle != INVALID_HANDLE_VALUE)
            {
                fileSize = file.Size();
            }
        }
        Resource *existing = Find(resName);
        if (existing != 0)
        {
            ReplaceBufferIfValid(existing, fileSize, fileSize, 0);
            result = true;
        }
        else
        {
            Resource *newRes = new Resource();
            if (newRes != 0)
            {
                newRes->SetName(resName);
                newRes->offset = 0;
                newRes->fileSize = fileSize;
                newRes->length = fileSize;
                newRes->source = this;
                map.Insert(&newRes->name, newRes);
                result = true;
                reinterpret_cast<TypeList *>(&list)->AddUnique(&resName->Right(3).ToLowerAscii());
            }
        }
    }
    return result;
}

} // namespace ECResMan

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x00821560)
bool ECResMan::DirectorySource::Decrypt(unsigned char *, unsigned int)
{
    return true;
}
