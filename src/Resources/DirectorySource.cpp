#include "ECResMan/DirectorySource.h"
#include "ECBase/ECListDirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/TypeList.h"
#include "Stub.h"
#include <intrin.h>

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

inline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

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

bool __cdecl IsValidResourceName(const ECBase::ECString &name, bool strictSingleDot);

static __forceinline ECBase::ECString *const &NextKey(ResourceMap &map, ResourceMap::Cursor &pos)
{
    ResourceMap::Cursor old(pos.first, pos.second);
    if (pos.second)
    {
        ++pos.first;
        if (pos.first == map.end())
            pos.second = false;
        return old.first->first;
    }
    return map.defaultKey;
}

static __forceinline bool FolderEndsWith(ECBase::ECString &folder, const ECBase::ECString &suffix)
{
    return folder.EndsWith(const_cast<ECBase::ECString *>(&suffix), 1);
}

// FUNCTION: 0x004CED00
bool DirectorySource::ListNames(NameList *out, ECBase::ECString *type, unsigned char loaded, unsigned int without)
{
    bool ok = true;
    if (static_cast<unsigned char>(without) == ok && field0xC0 == ok)
    {
        without = children.RawFirst() == 0 ? 0 : static_cast<unsigned int>(children.RawLast() - children.RawFirst());
        unsigned int i = 0;
        for (; ok == true && i < without;)
        {
            ECBase::ECString *child;
            if (children.RawFirst() == 0 || i >= static_cast<unsigned int>(children.RawLast() - children.RawFirst()))
            {
                child = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            }
            else
            {
                _ReadBarrier();
                child = children.RawFirst() + i;
            }
            // ResMan's legacy declaration represents this flag as a full stack
            // argument.
            ok &= Manager()->ListNames(out, child, type, *reinterpret_cast<void **>(&loaded), &g_emptyString);
            ++i;
        }
    }
    if (ok == true)
    {
        return ResourceSource::ListNames(out, type, loaded, 0);
    }
    return ok;
}

// FUNCTION: 0x004CEDF0
void DirectorySource::ReleaseChildren()
{
    unsigned int count =
        children.RawFirst() == 0 ? 0 : static_cast<unsigned int>(children.RawLast() - children.RawFirst());
    for (unsigned int i = 0; i < count; ++i)
    {
        ECBase::ECString *child;
        if (children.RawFirst() == 0 || i >= static_cast<unsigned int>(children.RawLast() - children.RawFirst()))
        {
            child = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        }
        else
        {
            _ReadBarrier();
            child = children.RawFirst() + i;
        }
        Manager()->ReleaseSource(*(ECBase::ECString *)(static_cast<void *>(child)));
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

namespace ECResMan
{

// FUNCTION: 0x004CF010
void *DirectorySource::Find(void *name)
{
    ECBase::ECString lowerName;
    ECBase::ECString *key;
    static_cast<ECBase::ECString *>(name)->ToLowerAscii(lowerName);
    key = &lowerName;
    Resource **slot = map.Find(key);
    Resource *result = *slot;
    if (result != 0 && result->markedForRemoval != 0)
    {
        result = 0;
    }
    return result;
}

// FUNCTION: 0x004CF0C0
bool DirectorySource::Remove(void *name)
{
    bool result = false;
    Resource *entry = static_cast<Resource *>(Find(name));
    if (entry != 0)
    {
        entry->markedForRemoval = 1;
        if (entry->referenceCount == 0)
        {
            ECBase::ECString *key = static_cast<ECBase::ECString *>(name);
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
    if (child90 != 0)
    {
        delete child90;
        child90 = 0;
    }
}

// FUNCTION: 0x004CF1B0
int DirectorySource::GetSortRank()
{
    return field0xC0 != 0;
}

// FUNCTION: 0x004CF690
bool DirectorySource::Scan(ECBase::ECDynArray<ECBase::ECString> *skip)
{
    bool result = false;
    ResMan *manager = Manager();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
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
                        ECBase::ECString *name;
                        if (i < skip->Count())
                        {
                            _ReadBarrier();
                            name = skip->RawFirst() + i;
                        }
                        else
                        {
                            name = &ECBase::ECDynArray<ECBase::ECString>::s_default;
                        }
                        skipped = item.name.PrefixEqualsNoCase(name, dot);
                    }
                }
                if (!skipped)
                {
                    if (item.isDirectory == 1)
                    {
                        if (field0xC0 == 1)
                        {
                            ECBase::ECString path = name + item.name + L"\\";
                            if (manager->AddSource(&path, 1, reinterpret_cast<void *>(priority), 0, 0,
                                                   reinterpret_cast<void *>(watchFlag), 0))
                            {
                                result = true;
                                children.push_back(path);
                            }
                        }
                    }
                    else if (item.name.EndsWithNoCase(L".erf", 4) == true)
                    {
                        if (field0xC0 == 1)
                        {
                            ECBase::ECString path = name + item.name;
                            if (manager->AddSource(&path, 3, reinterpret_cast<void *>(priority), 0, 0, 0, 0))
                            {
                                result = true;
                                children.push_back(path);
                            }
                        }
                    }
                    else if (item.name.EndsWithNoCase(L".rim", 4) == true)
                    {
                        if (field0xC0 == 1)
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
                        reinterpret_cast<Stub *>(manager)->NoOp_4(reinterpret_cast<int>(&item.name));
                    }
                }
                item = *files.GetNext(&pos);
            }
            if (watchFlag)
            {
                child90 = new ECFileAccess::FileAccess(folder, DAT_00AF044C, DAT_00AF0458, 2);
                if (child90)
                {
                    if (child90->handle != INVALID_HANDLE_VALUE)
                    {
                        result = true;
                        child90->BeginDirectoryWatch(0x1000);
                    }
                    else
                    {
                        delete child90;
                        child90 = 0;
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
            reinterpret_cast<Stub *>(Manager())->NoOp_4(reinterpret_cast<int>(name));
            Remove(name);
        } while (pos.second);
    }
    Scan(0);
}

// FUNCTION: 0x004CFC40
DirectorySource::DirectorySource(const ECBase::ECString &name, unsigned char subfolders, int priority,
                                 ECBase::ECDynArray<ECBase::ECString> *skip, unsigned char watch, int baseArg)
    : ResourceSource(name, priority, static_cast<unsigned char>(baseArg)), children(0)
{
    unk8C = 0;
    child90 = 0;
    field0xC0 = subfolders;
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
    if (unk8C != 0)
    {
        Manager()->UnindexSourceByType(this);
        Rescan();
        Manager()->IndexSourceByType(this);
    }
    unk8C = 0;
}

// FUNCTION: 0x004CFDD0
bool DirectorySource::Empty(bool a, bool b)
{
    bool result = true;
    bool isOpen = open;
    if (isOpen)
    {
        if (b == true && watchFlag == true)
        {
            if (Lock(true))
            {
                unsigned int changes = 0;
                if (child90)
                {
                    unk8C = reinterpret_cast<int>(child90->PollDirectoryChanges(&changes));
                    if (unk8C)
                        Reindex(changes);
                }
                if (!a)
                {
                    unk8C = reinterpret_cast<int>(child90->PollDirectoryChanges(&changes));
                    if (unk8C)
                        Reindex(changes);
                    if (field0xC0 == true)
                    {
                        ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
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
                                        Manager()->AddSource(&path, true, (int)priority, 0, 0, 0, 0);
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

inline __declspec(noinline) bool ResourceMap::Add(ECBase::ECString *const &key, Resource *const &val)
{
    return insert(value_type(key, val)).second;
}

// FUNCTION: 0x004D01E0
bool DirectorySource::Add(void *name, unsigned int size)
{
    ECBase::ECString *resName = static_cast<ECBase::ECString *>(name);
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
            if (file.handle != (void *)-1)
            {
                fileSize = file.Size();
            }
        }
        Resource *existing = static_cast<Resource *>(Find(resName));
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
                map.Add(&newRes->name, newRes);
                result = true;
                reinterpret_cast<TypeList *>(&list)->AddUnique(&resName->Right(3).ToLowerAscii());
            }
        }
    }
    return result;
}

} // namespace ECResMan

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x00821560)
bool ECResMan::DirectorySource::Decrypt(void *, unsigned int)
{
    return 1;
}
