#include "dao_vc8_intrin.h"
#include <new>
#include <string.h>
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "FxSDK.h"
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxHashTable.h"

namespace OC3Ent
{
namespace Face
{
FxArray<FxArchive *> *g_fxArchiveRegistry;

template <> inline FxArray<FxArchive *>::FxArray(unsigned int length)
{
    data = AllocateArrayStorage<FxArchive *>(length);
    capacity = length;
    count = 0;
}

template <> inline FxArray<FxArchive *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    capacity = 0;
    data = 0;
    count = 0;
}

static inline void ConstructArchiveRegistry(FxArray<FxArchive *> *p)
{
    new (p) FxArray<FxArchive *>(0u);
}

static inline void DestroyArchiveRegistry(FxArray<FxArchive *> *registry)
{
    if (registry)
        registry->~FxArray();
}

// The registry's word-array growth (folds with FxArray<unsigned int>::Reserve 0x00A10B20).
template <> void FxArray<FxArchive *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

// FUNCTION: 0x00A0E430
template <> void FxArray<FxClass *>::PushBack(FxClass *const &value)
{
    FxPushBackPointer(*this, value);
}

template <> void FxArray<FxObject *>::PushBack(FxObject *const &value)
{
    FxPushBackPointer(*this, value);
}

template <> inline FxArray<FxObject *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> inline FxArray<FxArchive::Directory::ObjectReference *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end);

template <> inline FxArray<FxArchive::ClassVersion>::FxArray(const unsigned int &length, ReserveStorage)
{
    data = AllocateArrayStorage<FxArchive::ClassVersion>(length);
    capacity = length;
    count = 0;
}

// Folds into FxArray<FxUnknown_00A09060::Entry>::~FxArray (0x00A09450, FxName's object).
template <> inline FxArray<FxArchive::ClassVersion>::~FxArray()
{
    FUN_00A1AB10(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0DE30
FxArchive::FxArchive(FxArchiveStore *stream, int accessMode, int order)
{
    progressInterval = 0.0f;
    progress = 0.0f;
    store = stream;
    lastProgress = 0.0f;
    mode = accessMode;
    byteOrder = order;
    active = false;
    version = 0;
    licenseeName = 0;
    licenseeNameLength = 0;
    licenseeProjectName = 0;
    licenseeProjectNameLength = 0;
    licenseeVersion = 0;
    progressCallback = 0;
    bytesProcessed = 0;
}

// FUNCTION: 0x00A0DE80
void FxArchive::SetProgressCallback(void (*callback)(float), float interval)
{
    if (IsLoading())
    {
        progressCallback = callback;
        progressInterval = interval;
    }
}

// FUNCTION: 0x00A0DEA0
FxArchive::HeaderString::HeaderString(const char *text)
{
    unsigned int length = strlen(text);
    size = length + 1;
    data = static_cast<char *>(FxAlloc(length + 1));
    memcpy(data, text, length);
    data[length] = 0;
}

static __forceinline void SwapBytes(void *buffer, unsigned int size)
{
    unsigned char *bytes = static_cast<unsigned char *>(buffer);
    unsigned int left = 0, right = size - 1;
    do
    {
        bytes[left] ^= bytes[right];
        bytes[right] ^= bytes[left];
        bytes[left] ^= bytes[right];
        ++left;
        --right;
    } while (left < right);
}

template <class T> FxArchive &SerializeValue(FxArchive &archive, T &value)
{
    if (archive.active)
    {
        if (archive.IsSaving())
        {
            if (archive.byteOrder == 1)
            {
                if (sizeof(T) > 1)
                {
                    T temporary = value;
                    SwapBytes(&temporary, sizeof(T));
                    archive.store->vf14(&temporary, sizeof(temporary));
                }
                else
                    archive.store->vf14(&value, sizeof(value));
            }
            else
            {
                archive.store->vf14(&value, sizeof(value));
            }
        }
        else
        {
            archive.store->vfunction5(&value, sizeof(value));
            if (archive.byteOrder == 1 && sizeof(T) > 1)
                SwapBytes(&value, sizeof(T));
        }
    }
    return archive;
}

// FUNCTION: 0x00A0DEF0 OC3Ent::Face::SerializeValue<unsigned char>
template FxArchive &SerializeValue(FxArchive &, unsigned char &);

// FUNCTION: 0x00A0DF50 OC3Ent::Face::SerializeValue<unsigned short>
template FxArchive &SerializeValue(FxArchive &, unsigned short &);

// FUNCTION: 0x00A0E020 OC3Ent::Face::SerializeValue<unsigned int>
template FxArchive &SerializeValue(FxArchive &, unsigned int &);

// FUNCTION: 0x00A0E0F0 OC3Ent::Face::SerializeValue<float>
template FxArchive &SerializeValue(FxArchive &, float &);

// FUNCTION: 0x00A0E1C0
unsigned int FxArchive::ClassVersions::NumUsedBuckets() const
{
    unsigned int used = 0;
    for (unsigned int i = 0; i < 128; ++i)
        if (buckets[i].count)
            ++used;
    return used;
}

// FUNCTION: 0x00A0E200
FxObject *FxArchive::GetObject(unsigned int index)
{
    if (index != ~0u && index < directory->objects.count)
        return directory->objects[index];
    return 0;
}

// The index of an object in an archive's object list, or ~0u.
static inline unsigned IndexOfObject(const FxArray<FxObject *> &objects, const FxObject *object)
{
    for (unsigned i = 0; i < objects.count; ++i)
        if (object == objects.data[i])
            return i;
    return ~0u;
}

// FUNCTION: 0x00A0E220
unsigned int FxArchive::FindObject(const FxObject *object)
{
    return IndexOfObject(directory->objects, object);
}

// FUNCTION: 0x00A0E250
FxRefString **FxArchive::GetNameTableEntry(unsigned int index)
{
    return directory->names.entries[index].name.entry;
}

static inline void UpdateProgress(FxArchive &archive, int size)
{
    if (archive.progressCallback)
    {
        archive.bytesProcessed += size;
        float fraction = static_cast<float>(archive.bytesProcessed) / archive.totalBytes;
        archive.progress = fraction;
        if (fraction - archive.lastProgress >= archive.progressInterval)
        {
            archive.progressCallback(fraction);
            archive.lastProgress = archive.progress;
        }
    }
}

// FUNCTION: 0x00A0E270
FxArchive &FxArchive::operator<<(unsigned char &value)
{
    SerializeValue(*this, value);
    UpdateProgress(*this, sizeof(value));
    return *this;
}

// FUNCTION: 0x00A0E2E0
FxArchive &FxArchive::operator<<(unsigned short &value)
{
    SerializeValue(*this, value);
    UpdateProgress(*this, sizeof(value));
    return *this;
}

// FUNCTION: 0x00A0E350
FxArchive &FxArchive::operator<<(unsigned int &value)
{
    SerializeValue(*this, value);
    UpdateProgress(*this, sizeof(value));
    return *this;
}

// FUNCTION: 0x00A0E3C0
FxArchive &FxArchive::operator<<(float &value)
{
    SerializeValue(*this, value);
    UpdateProgress(*this, sizeof(value));
    return *this;
}

// FUNCTION: 0x00A0E4D0
FxArchive::NameEntry::NameEntry()
{
}

// FUNCTION: 0x00A0E530
FxArchive::NameEntry::NameEntry(const FxString &value) : text(value.buf)
{
}

// FUNCTION: 0x00A0E590
unsigned FxArchive::AddObject(FxObject *node, unsigned index)
{
    unsigned slot = index;
    if (node)
    {
        if (slot == ~0u)
        {
            unsigned found = IndexOfObject(directory->objects, node);
            if (found != ~0u)
                return found;
            slot = directory->objects.count;
            directory->objects.PushBack(node);
            return slot;
        }

        if (slot >= directory->objects.count)
        {
            unsigned toAppend = slot == 0 ? 1 : slot - directory->objects.count + 1;
            for (unsigned j = 0; j < toAppend; ++j)
            {
                directory->objects.PushBack(0);
            }
        }
        directory->objects[slot] = node;
        return slot;
    }
    return ~0u;
}

// FUNCTION: 0x00A0E640
FxArchive::NameEntry::~NameEntry()
{
}

// FUNCTION: 0x00A0E6C0
void FUN_00A0E6C0(FxArchive::NameEntry *entry)
{
    new (entry) FxArchive::NameEntry;
}

// FUNCTION: 0x00A0E710
FxArchive::NameEntry::NameEntry(const NameEntry &other) : text(other.text.buf), name(other.name)
{
}

// FUNCTION: 0x00A0E770
void FxArchive::NameDirectory::InternNames()
{
    unsigned int count = entries.count;
    for (unsigned int i = 0; i < count; ++i)
        entries[i].name = FxName(entries[i].text.c_str());
}

// FUNCTION: 0x00A0E830
void FUN_00A0E830()
{
    if (!g_fxArchiveRegistry)
    {
        g_fxArchiveRegistry = static_cast<FxArray<FxArchive *> *>(FxAlloc(sizeof(*g_fxArchiveRegistry)));
        ConstructArchiveRegistry(g_fxArchiveRegistry);
    }
}

// FUNCTION: 0x00A0E8A0
void FxArchive::DiscardObjects(bool destroy)
{
    unsigned count = directory->references.count;
    for (unsigned i = 0; i < count; ++i)
    {
        Directory::ObjectReference *entry = directory->references[i];
        if (destroy)
            entry->vf04();
        entry->archive = 0;
        entry->position = 0;
    }
    FxArray<Directory::ObjectReference *> &references = directory->references;
    FxArray<Directory::ObjectReference *> empty;
    FxSwap(references.data, empty.data);
    FxSwap(references.capacity, empty.capacity);
    FxSwap(references.count, empty.count);
}

// FUNCTION: 0x00A0E920
void ConstructArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source)
{
    new (destination) FxArchive::NameEntry(source);
}

// FUNCTION: 0x00A0E970
void ConstructClassVersion(FxArchive::ClassVersion *destination, const FxArchive::ClassVersion *source)
{
    new (destination) FxArchive::ClassVersion(*source);
}

static inline void ReadNameVersion(FxArchive &archive, VersionSlot &slot)
{
    if (archive.version < 1700 && archive.IsLoading())
    {
        slot.raw = 0;
        archive << slot.value;
    }
}

// FUNCTION: 0x00A0E9D0
template <> int FxArray<FxArchive::NameEntry>::FindText(FxString &value)
{
    unsigned int length = count;
    unsigned int index = 0;
    if (length > 0)
    {
        do
        {
            FxArchive::NameEntry &entry = data[index];
            if (FUN_00A08D30(entry.text, value))
                return index;
            ++index;
        } while (index < length);
    }
    return -1;
}

// FUNCTION: 0x00A0EA20
bool FxArchive::ClassVersions::Find(const char *text, unsigned short &out)
{
    unsigned hash = 0x1505;
    HashNodeName(hash, text, strlen(text));
    FxArray<ClassVersion> *bucket = &buckets[hash & 0x7f];
    ClassVersion *p = bucket->data;
    ClassVersion *end = p + bucket->count;
    while (p != end)
    {
        if (p->name == text)
        {
            ++hits;
            out = p->version;
            return true;
        }
        ++p;
    }
    return false;
}

// FUNCTION: 0x00A0EAB0
template <> void FxArray<FxArchive::NameEntry>::Clear()
{
    FxArchive::NameEntry *end = data + count;
    for (FxArchive::NameEntry *entry = data; entry != end; ++entry)
        if (entry)
            entry->~NameEntry();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> inline FxArray<FxArchive::NameEntry>::~FxArray()
{
    Clear();
}

template <> inline FxArray<FxArchive::NameEntry>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxArchive::NameEntry *>(FxAlloc(length * sizeof(FxArchive::NameEntry)));
    capacity = length;
    count = 0;
}

// FUNCTION: 0x00A0EB00
template <> void FxArray<FxArchive::NameEntry>::PushBack(const FxArchive::NameEntry &value)
{
    if (count >= capacity)
    {
        unsigned int length;
        if (capacity == 0)
            length = 1;
        else
            length = capacity * 2;
        FxArray tmp(length);
        for (; tmp.count < count; ++tmp.count)
        {
            const FxArchive::NameEntry &source = data[tmp.count];
            FxArchive::NameEntry *destination = tmp.data + tmp.count;
            new (destination) FxArchive::NameEntry(&source);
        }
        ConstructArchiveNameEntry(&tmp.data[tmp.count], value);
        ++tmp.count;
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        FxSwap(count, tmp.count);
    }
    else
    {
        ConstructArchiveNameEntry(&data[count], value);
        ++count;
    }
}

// FUNCTION: 0x00A0ECA0
template <> FxArchive &FxArray<FxArchive::NameEntry>::Serialize(FxArchive &stream)
{
    VersionSlot index;
    unsigned version = stream.version;
    if (version < 1700 && stream.IsLoading())
    {
        index.raw = 0;
        stream << index.value;
    }

    unsigned length;
    unsigned offset = 0;
    length = count;
    stream << length;
    VersionSlot newCapacity;
    if (stream.IsSaving())
    {
        for (index.raw = 0; index.raw < length; ++index.raw)
        {
            FxArchive::NameEntry *element = data + offset;
            ReadNameVersion(stream, newCapacity);
            element->text.Serialize(&stream);
            ++offset;
        }
        return stream;
    }

    FxArray temp(length, newCapacity.raw, offset);
    unsigned savedCapacity = temp.capacity;
    if (length > 0)
    {
        unsigned itemIndex = offset;
        FxArchive::NameEntry *p = temp.data;
        do
        {
            FUN_00A0E6C0(p);
            VersionSlot version;
            ReadNameVersion(stream, version);
            p->text.Serialize(&stream);
            ++itemIndex;
            ++p;
        } while (itemIndex < length);
        savedCapacity = newCapacity.raw;
    }

    temp.capacity = savedCapacity;
    temp.count = length;
    FxSwap(data, temp.data);
    FxSwap(capacity, temp.capacity);
    FxSwap(count, temp.count);
    return stream;
}

// FUNCTION: 0x00A0EE60
template <> void FxArray<FxArchive::ClassVersion>::PushBack(const FxArchive::ClassVersion &entry)
{
    if (count >= capacity)
    {
        unsigned int length;
        if (capacity == 0)
            length = 1;
        else
            length = capacity * 2;
        FxArray replacement(length, reserveStorage);
        for (; replacement.count < count; ++replacement.count)
        {
            const FxArchive::ClassVersion &source = data[replacement.count];
            FxArchive::ClassVersion *destination = replacement.data + replacement.count;
            new (destination) FxArchive::ClassVersion(&source);
        }
        ConstructClassVersion(replacement.data + replacement.count, &entry);
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        ++replacement.count;
        FxSwap(count, replacement.count);
    }
    else
    {
        ConstructClassVersion(data + count, &entry);
        ++count;
    }
}

// FUNCTION: 0x00A0F000 OC3Ent::Face::FxArray<OC3Ent::Face::FxArchive::NameEntry>::~FxArray

// FUNCTION: 0x00A0F010
int FxArchive::AddName(FxString *text)
{
    int result = -1;
    if (text)
    {
        result = directory->names.entries.FindText(*text);
        if (result == -1)
        {
            directory->names.entries.PushBack(NameEntry(*text));
            result = directory->names.entries.count - 1;
        }
    }
    return result;
}

// FUNCTION: 0x00A0F0A0
bool FxArchive::ClassVersions::Insert(const char *text, const unsigned short &version)
{
    unsigned hash = 0x1505;
    HashNodeName(hash, text, strlen(text));
    FxArray<ClassVersion> *bucket = &buckets[hash & 0x7f];
    ClassVersion *entry = bucket->data;
    ClassVersion *end = bucket->data + bucket->count;
    for (;;)
    {
        if (entry == end)
        {
            if (bucket->count)
                ++collisions;
            ++count;
            FxString name(text, 0xffffffff);
            ClassVersion item(name, version);
            bucket->PushBack(item);
            return true;
        }
        if (entry->name == text)
        {
            ++hits;
            return false;
        }
        ++entry;
    }
}

static inline void SerializeClassEntry(FxArchive &stream, FxArchive::ClassVersion &entry)
{
    FxArchive *archive = entry.name.Serialize(&stream);
    SerializeValue(*archive, entry.version);
    UpdateProgress(*archive, sizeof(entry.version));
}

// FUNCTION: 0x00A0F1E0
FxArchive &FxArchive::ClassVersions::Serialize(FxArchive &stream)
{
    unsigned i;
    unsigned count = 0;
    if (stream.IsSaving())
        count = NumUsedBuckets();
    stream << count;
    if (stream.IsSaving())
    {
        for (i = 0; i < 128; ++i)
        {
            if (buckets[i].count)
            {
                stream << i;
                FxArray<ClassVersion> &bucket = buckets[i];
                unsigned length = bucket.count;
                stream << length;
                ClassVersion *entry = bucket.data;
                ClassVersion *end = entry + bucket.count;
                for (; entry != end; ++entry)
                {
                    SerializeClassEntry(stream, *entry);
                }
            }
        }
    }

    else if (stream.IsLoading())
    {
        for (i = 0; i < count; ++i)
        {
            unsigned index = 0;
            unsigned length;
            stream << index;
            length = 0;
            stream << length;
            for (unsigned j = 0; j < length; ++j)
            {
                ClassVersion entry;
                SerializeClassEntry(stream, entry);
                buckets[index].PushBack(entry);
            }
        }
    }

    if (stream.IsLoading())
    {
        this->count = 0;
        removed = 0;
        collisions = 0;
        hits = 0;
    }
    return stream;
}

// FUNCTION: 0x00A0F490
void FxArchive::NameDirectory::CacheClassVersion(const char *name)
{
    FxClass *type;
    {
        FxName key(name);
        type = FUN_00A0DBC0(key);
    }
    unsigned short version = type->GetCurrentVersion();
    versions.Insert(name, version);
}

// FUNCTION: 0x00A0F520
unsigned short FxArchive::SerializeClassVersion(const char *name, bool update, unsigned short value)
{
    unsigned short local = 0;
    if (version >= 1700)
    {
        if (IsSaving())
        {
            if (update)
            {
                unsigned short entry = value;
                directory->names.versions.Insert(name, entry);
            }
            else
            {
                directory->names.CacheClassVersion(name);
            }
        }
        VersionSlot result;
        result.raw = 0;
        directory->names.versions.Find(name, result.value);
        result.raw = result.value;
        return result.raw;
    }
    *this << local;
    return local;
}

// FUNCTION: 0x00A0F5C0
void FxArchive::ClassVersions::Clear()
{
    for (unsigned int i = 0; i < 128; ++i)
    {
        FxArray<ClassVersion> &bucket = buckets[i];
        FxArrayStorage<ClassVersion> old;
        old.data = 0;
        old.capacity = 0;
        old.count = 0;
        FxSwap(bucket.data, old.data);
        FxSwap(bucket.capacity, old.capacity);
        FxSwap(bucket.count, old.count);
        ClassVersion *end = old.data + old.count;
        for (ClassVersion *item = old.data; item != end; ++item)
            if (item)
                item->~ClassVersion();
        FxFree(old.data, old.capacity * sizeof(ClassVersion));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

// FUNCTION: 0x00A0F650
FxArchive &operator<<(FxArchive &archive, FxArchive::NameDirectory &directory)
{
    unsigned short version = 1;
    archive << version;
    if (version >= 1)
        directory.versions.Serialize(archive);
    directory.entries.Serialize(archive) << directory.numObjects;
    if (archive.IsLoading())
        directory.InternNames();
    return archive;
}

// FUNCTION: 0x00A0F6B0
FxArchive::ClassVersions::~ClassVersions()
{
    Clear();
}

inline FxArchive::ClassVersions::ClassVersions() : count(0), removed(0), collisions(0), hits(0)
{
}

// FUNCTION: 0x00A0F720
FxArchive::NameDirectory::NameDirectory()
{
}

// FUNCTION: 0x00A0F790 OC3Ent::Face::FxArchive::NameDirectory::~NameDirectory

// FUNCTION: 0x00A0F7F0
FxArchive::Directory::Directory()
{
}

// FUNCTION: 0x00A0F850
FxArchive::Directory::~Directory()
{
}

// FUNCTION: 0x00A0F8E0
void FxArchive::Open()
{
    new (directory = static_cast<Directory *>(FxAlloc(sizeof(*directory)))) Directory;
    if (!store)
        return;

    if (IsSaving())
    {
        version = FUN_00A09F70();
        HeaderString first(FUN_00A09F90().c_str());
        licenseeName = first.Release();
        licenseeNameLength = first.size - 1;
        HeaderString second(FUN_00A09FC0().c_str());
        licenseeProjectName = second.Release();
        licenseeProjectNameLength = second.size - 1;
        licenseeVersion = FUN_00A09F80();

        store->vf08();
        if (!store->vfunction1())
            return;
        active = true;

        unsigned char tag[4];
        tag[0] = 'B';
        tag[1] = 'I';
        tag[2] = 'O';
        if (!byteOrder)
        {
            tag[3] = 'E';
            byteOrder = 0;
        }
        else
        {
            tag[3] = 'B';
            byteOrder = 1;
        }
        *this << tag[0];
        *this << tag[1];
        *this << tag[2];
        *this << tag[3];
        *this << version;
        *this << licenseeNameLength;
        SerializeBytes(licenseeName, licenseeNameLength);
        *this << licenseeProjectNameLength;
        SerializeBytes(licenseeProjectName, licenseeProjectNameLength);
        *this << licenseeVersion;
        totalBytes = 0.0f;
        active = store->vfunction1();
        return;
    }

    store->vfunction2();
    if (store->vfunction1())
        active = true;
    totalBytes = static_cast<float>(store->vf20());
    if (totalBytes > 4.0f)
    {
        unsigned char tag[4];
        *this << tag[0];
        *this << tag[1];
        *this << tag[2];
        *this << tag[3];

        if (((tag[0] == 'F' && tag[1] == 'A' && tag[2] == 'C') || (tag[0] == 'B' && tag[1] == 'I' && tag[2] == 'O')) &&
            (tag[3] == 'E' || tag[3] == 'B'))
        {
            if (tag[3] == 'E')
                byteOrder = 0;
            else
                byteOrder = 1;

            *this << version;
            if (version > FUN_00A09F70())
            {
                store->vf0C();
                totalBytes = 0.0f;
                active = store->vfunction1();
                return;
            }

            if (version < 1700)
            {
                unsigned short legacyVersion = 0;
                *this << legacyVersion;
            }
            *this << licenseeNameLength;
            licenseeName = static_cast<char *>(FxAlloc(licenseeNameLength + 1));
            SerializeBytes(licenseeName, licenseeNameLength);
            licenseeName[licenseeNameLength] = 0;

            if (version < 1700)
            {
                unsigned short legacyVersion = 0;
                *this << legacyVersion;
            }
            *this << licenseeProjectNameLength;
            licenseeProjectName = static_cast<char *>(FxAlloc(licenseeProjectNameLength + 1));
            SerializeBytes(licenseeProjectName, licenseeProjectNameLength);
            licenseeProjectName[licenseeProjectNameLength] = 0;

            *this << licenseeVersion;
            if (version >= 1600)
            {
                *this << directory->names;
                directory->objects.Reserve(directory->names.numObjects);
            }
            active = store->vfunction1();
            return;
        }
    }
    store->vf0C();
    totalBytes = 0.0f;
    active = store->vfunction1();
}

// Destroys a heap object made with FxAlloc and clears the pointer.
template <class T> inline void FxDelete(T *&object)
{
    if (object)
        object->~T();
    FxFree(object, sizeof(T));
    object = 0;
}

// FUNCTION: 0x00A0FD00
void FxArchive::Close()
{
    if (licenseeName)
    {
        FxFree(licenseeName, licenseeNameLength + 1);
        licenseeName = 0;
        licenseeNameLength = 0;
    }
    if (licenseeProjectName)
    {
        FxFree(licenseeProjectName, licenseeProjectNameLength + 1);
        licenseeProjectName = 0;
        licenseeProjectNameLength = 0;
    }
    DiscardObjects(false);
    FxDelete(directory);
    if (store)
    {
        unsigned size = store->GetKind();
        store->vf0C();
        store->Destroy();
        FxFree(store, size);
        store = 0;
    }
    active = false;
}

// FUNCTION: 0x00A0FDA0
FxArchive::~FxArchive()
{
    Close();
}

// FUNCTION: 0x00A0FDB0
void FUN_00A0FDB0(bool destroy)
{
    FxArray<FxArchive *> *a = g_fxArchiveRegistry;
    if (a)
    {
        unsigned count = a->count;
        for (unsigned i = 0; i < count; ++i)
        {
            FxArchive *p;
            if (a && (p = (*a)[i]) != 0)
            {
                p->DiscardObjects(destroy);
                p->Close();
                FxFree(p, sizeof(*p));
                (*g_fxArchiveRegistry)[i] = 0;
                a = g_fxArchiveRegistry;
            }
        }
        FxArray<FxArchive *> old;
        FxSwap(a->data, old.data);
        FxSwap(a->capacity, old.capacity);
        FxSwap(a->count, old.count);
    }
}

// FUNCTION: 0x00A0FE40
void FUN_00A0FE40()
{
    FUN_00A0FDB0(false);
    DestroyArchiveRegistry(g_fxArchiveRegistry);
    FxFree(g_fxArchiveRegistry, sizeof(*g_fxArchiveRegistry));
    g_fxArchiveRegistry = 0;
}

// Folded with Stub::GetDword_0x10 at 0x0041F050.
unsigned int FxArchive::GetArchiveVersion() const
{
    return version;
}

} // namespace Face
} // namespace OC3Ent
