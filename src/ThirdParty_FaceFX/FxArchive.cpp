#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"

bool FUN_00A08D30(OC3Ent::Face::FxString &lhs, OC3Ent::Face::FxString &rhs);

namespace OC3Ent
{
namespace Face
{
template <class T> static __forceinline void FxConstruct(T *where)
{
    new (where) T(0u);
}

unsigned int FUN_00A09F70();

unsigned int FUN_00A09F80();

FxString FUN_00A09F90();

FxString FUN_00A09FC0();

FxArray<FxArchive *> *g_fxArchiveRegistry;

static __forceinline void DestroyArchiveRegistry(FxArray<FxArchive *> *registry)
{
    if (registry)
    {
        FxFree(registry->data, registry->capacity * sizeof(*registry->data));
        registry->capacity = 0;
        registry->data = 0;
        registry->count = 0;
    }
}

// The registry's word-array growth (folds with FxArray<unsigned int>::Reserve 0x00A10B20).
template <> void FxArray<FxArchive *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

void FUN_00A0FDB0(bool);

FxClass *FUN_00A0DBC0(const FxName &name);

static __forceinline const char *ArchiveNameCString(FxString &text)
{
    if (!text.buf.data)
    {
        char *buffer = static_cast<char *>(FxAlloc(16));
        char *old = text.buf.data;
        text.buf.data = buffer;
        unsigned int capacity = text.buf.size;
        text.buf.size = 16;
        (volatile unsigned int &)text.buf.length = 0;
        FxFree(old, capacity);
    }
    text.buf.data[text.buf.length] = 0;
    return text.buf.data;
}

FxArchive &FUN_00A0DEF0(FxArchive &archive, unsigned char &value);

FxArchive &FUN_00A0DF50(FxArchive &archive, unsigned short &value);

FxArchive &FUN_00A0E020(FxArchive &archive, unsigned int &value);

FxArchive &FUN_00A0E0F0(FxArchive &archive, float &value);

static __forceinline bool ArchiveIsSaving(const FxArchive &archive)
{
    return archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
}

template <> void FxArray<FxObject *>::PushBack(FxObject *const &value)
{
    FxPushBackPointer(*this, value);
}

template <> inline FxArray<FxArchive::NameEntry>::~FxArray();

template <> __forceinline FxArray<FxObject *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<FxArchive::Directory::ObjectReference *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> FxArchive &FxArray<FxArchive::NameEntry>::Serialize(FxArchive &stream);

// Keep the bucket insertion and string buffer copy bodies visible to VC8.
// It uses them to prove that the local entry does not escape.
void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end);

static __forceinline FxArchive::ClassVersion *AllocateClassVersions(const unsigned int &length)
{
    return !length ? 0 : static_cast<FxArchive::ClassVersion *>(FxAlloc(length * sizeof(FxArchive::ClassVersion)));
}

template <> __forceinline FxArray<FxArchive::ClassVersion>::FxArray(const unsigned int &length, ReserveStorage)
{
    data = AllocateClassVersions(length);
    capacity = length;
    count = 0;
}

// Folds into FxArray<FxUnknown_00A09060::Entry>::~FxArray (0x00A09450, FxName's object).
template <> __forceinline FxArray<FxArchive::ClassVersion>::~FxArray()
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

// FUNCTION: 0x00A0DEF0
FxArchive &FUN_00A0DEF0(FxArchive &input, unsigned char &item)
{
    FxArchive *archive = &input;
    if (archive->active)
    {
        if (ArchiveIsSaving(*archive))
        {
            if (archive->byteOrder == 1)
                archive->store->vf14(&item, 1);
            else
                archive->store->vf14(&item, 1);
        }
        else
        {
            archive->store->vfunction5(&item, 1);
        }
    }
    return *archive;
}

// FUNCTION: 0x00A0DF50
FxArchive &FUN_00A0DF50(FxArchive &archive, unsigned short &value)
{
    FxArchive *result = &archive;
    if (!result->active)
        return *result;
    bool writing = result->mode == 4 || result->mode == 2 || result->mode == 3;
    if (writing)
    {
        if (result->byteOrder == 1)
        {
            union {
                unsigned raw;
                char bytes[4];
            } temp;
            temp.raw = value;
            unsigned i = 0, j = 1;
            do
            {
                temp.bytes[i] ^= temp.bytes[j];
                temp.bytes[j] ^= temp.bytes[i];
                temp.bytes[i] ^= temp.bytes[j];
                ++i;
                --j;
            } while (i < j);
            result->store->vf14(&temp.raw, 2);
            return *result;
        }
        result->store->vf14(&value, 2);
        return *result;
    }
    result->store->vfunction5(&value, 2);
    if (result->byteOrder == 1)
    {
        unsigned i = 0, j = 1;
        char *bytes = reinterpret_cast<char *>(&value);
        do
        {
            bytes[i] ^= bytes[j];
            bytes[j] ^= bytes[i];
            bytes[i] ^= bytes[j];
            ++i;
            --j;
        } while (i < j);
    }
    return *result;
}

// FUNCTION: 0x00A0E020
FxArchive &FUN_00A0E020(FxArchive &input, unsigned int &value)
{
    FxArchive *archive = &input;
    FxArchive *result = archive;
    if (archive->active)
    {
        if (ArchiveIsSaving(*archive))
        {
            if (archive->byteOrder == 1)
            {
                union {
                    unsigned int raw;
                    unsigned char bytes[4];
                } temporary;
                temporary.raw = value;
                unsigned left = 0, right = 3;
                do
                {
                    temporary.bytes[left] ^= temporary.bytes[right];
                    temporary.bytes[right] ^= temporary.bytes[left];
                    temporary.bytes[left] ^= temporary.bytes[right];
                    ++left;
                    --right;
                } while (left < right);
                result->store->vf14(&temporary.raw, 4);
            }
            else
            {
                result->store->vf14(&value, 4);
            }
            return *result;
        }
        else
        {
            result->store->vfunction5(&value, 4);
            if (result->byteOrder == 1)
            {
                unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
                unsigned left = 0, right = 3;
                do
                {
                    bytes[left] ^= bytes[right];
                    bytes[right] ^= bytes[left];
                    bytes[left] ^= bytes[right];
                    ++left;
                    --right;
                } while (left < right);
            }
        }
    }
    return *result;
}

// FUNCTION: 0x00A0E0F0
FxArchive &FUN_00A0E0F0(FxArchive &archive, float &value)
{
    if (archive.active)
    {
        bool saving = ArchiveIsSaving(archive);
        if (saving)
        {
            if (archive.byteOrder == 1)
            {
                union {
                    float raw;
                    char bytes[4];
                } temporary;
                temporary.raw = value;
                unsigned left = 0, right = 3;
                do
                {
                    temporary.bytes[left] ^= temporary.bytes[right];
                    temporary.bytes[right] ^= temporary.bytes[left];
                    temporary.bytes[left] ^= temporary.bytes[right];
                    ++left;
                    --right;
                } while (left < right);
                archive.store->vf14(&temporary.raw, 4);
            }
            else
            {
                archive.store->vf14(&value, 4);
            }
        }
        else
        {
            archive.store->vfunction5(&value, 4);
            if (archive.byteOrder == 1)
            {
                char *bytes = reinterpret_cast<char *>(&value);
                unsigned left = 0, right = 3;
                do
                {
                    bytes[left] ^= bytes[right];
                    bytes[right] ^= bytes[left];
                    bytes[left] ^= bytes[right];
                    ++left;
                    --right;
                } while (left < right);
            }
        }
    }
    return archive;
}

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
        return directory->objects.data[index];
    return 0;
}

// FUNCTION: 0x00A0E220
unsigned int FxArchive::FindObject(const FxObject *object)
{
    unsigned int count = directory->objects.count;
    unsigned int i = 0;
    if (count > 0)
    {
        FxObject **current = directory->objects.data;
        do
        {
            if (object == *current)
                return i;
            ++i;
            ++current;
        } while (i < count);
    }
    return ~0u;
}

// FUNCTION: 0x00A0E250
FxRefString **FxArchive::GetNameTableEntry(unsigned int index)
{
    return directory->names.entries.data[index].name.entry;
}

// FUNCTION: 0x00A0E270
FxArchive &FxArchive::operator<<(unsigned char &value)
{
    FUN_00A0DEF0(*this, value);
    if (progressCallback)
    {
        bytesProcessed += 1;
        float fraction = (float)bytesProcessed / totalBytes;
        progress = fraction;
        if (fraction - lastProgress >= progressInterval)
        {
            progressCallback(fraction);
            lastProgress = progress;
        }
    }
    return *this;
}

// FUNCTION: 0x00A0E2E0
FxArchive &FxArchive::operator<<(unsigned short &value)
{
    FUN_00A0DF50(*this, value);
    if (progressCallback)
    {
        bytesProcessed += 2;
        float fraction = (float)bytesProcessed / totalBytes;
        progress = fraction;
        if (fraction - lastProgress >= progressInterval)
        {
            progressCallback(fraction);
            lastProgress = progress;
        }
    }
    return *this;
}

// FUNCTION: 0x00A0E350
FxArchive &FxArchive::operator<<(unsigned int &value)
{
    FUN_00A0E020(*this, value);
    if (progressCallback)
    {
        bytesProcessed += 4;
        float fraction = (float)bytesProcessed / totalBytes;
        progress = fraction;
        if (fraction - lastProgress >= progressInterval)
        {
            progressCallback(fraction);
            lastProgress = progress;
        }
    }
    return *this;
}

// FUNCTION: 0x00A0E3C0
FxArchive &FxArchive::operator<<(float &value)
{
    FUN_00A0E0F0(*this, value);
    if (progressCallback)
    {
        bytesProcessed += 4;
        float fraction = (float)bytesProcessed / totalBytes;
        progress = fraction;
        if (fraction - lastProgress >= progressInterval)
        {
            progressCallback(fraction);
            lastProgress = progress;
        }
    }
    return *this;
}

// FUNCTION: 0x00A0E430
template <> void FxArray<FxClass *>::PushBack(FxClass *const &value)
{
    if (count >= capacity)
    {
        struct Growth
        {
            FxClass **data;
            unsigned int capacity, count;
        } temp;
        if (capacity == 0)
            temp.capacity = 1;
        else
        {
            temp.capacity = capacity * 2;
            if (!temp.capacity)
            {
                temp.data = 0;
                goto copyElements;
            }
        }
        temp.data = (FxClass **)FxAlloc(temp.capacity * 4);
    copyElements:
        temp.count = 0;
        for (; temp.count < count; ++temp.count)
        {
            FxClass **dest = temp.data + temp.count;
            if (dest)
                *dest = data[temp.count];
        }
        FxClass **dest = temp.data + temp.count;
        if (dest)
            *dest = value;
        FxClass **old = data;
        data = temp.data;
        unsigned oldCapacity = capacity;
        (volatile unsigned &)capacity = temp.capacity;
        (volatile unsigned &)count = temp.count + 1;
        FxFree(old, oldCapacity * 4);
    }
    else
    {
        FxClass **p = data + count;
        if (p)
            *p = value;
        ++count;
    }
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
unsigned FxArchive::AddObject(FxObject *storedNode, unsigned index)
{
    FxObject *const node = static_cast<FxObject *volatile &>(storedNode);
    unsigned slot = index;
    if (node)
    {
        if (slot == ~0u)
        {
            unsigned i = 0;
            unsigned count = directory->objects.count;
            while (i < count)
            {
                if (node == directory->objects.data[i])
                    goto found;
                ++i;
            }
            goto append;
        found:
            if (i != ~0u)
                return i;
        append:
            FxArray<FxObject *> *array = &static_cast<Directory *volatile &>(directory)->objects;
            slot = array->count;
            array->PushBack(storedNode);
            return slot;
        }

        if (slot >= directory->objects.count)
        {
            unsigned toAppend = slot == 0 ? 1 : slot - directory->objects.count + 1;
            for (unsigned j = 0; j < toAppend; ++j)
            {
                storedNode = 0;
                directory->objects.PushBack(storedNode);
            }
        }
        directory->objects.data[slot] = node;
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
    if (entries.count > 0)
    {
        unsigned int i = 0;
        unsigned int count = entries.count;
        for (; i < count; ++i)
            entries.data[i].name = FxName(ArchiveNameCString(entries.data[i].text));
    }
}

template <> inline FxArray<FxArchive *>::FxArray(unsigned int length)
{
    data = length == 0 ? 0 : static_cast<FxArchive **>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

static inline void ConstructArchiveRegistry(FxArray<FxArchive *> *p)
{
    new (p) FxArray<FxArchive *>(0u);
}

template <> inline FxArray<FxArchive::ClassVersion>::FxArray(DefaultConstruct)
{
    data = 0;
    capacity = 0;
    count = 0;
}

template <> inline FxArray<FxArchive::Directory::ObjectReference *>::FxArray(DefaultConstruct)
{
    data = 0;
    capacity = 0;
    count = 0;
}

template <> inline FxArray<FxObject *>::FxArray(DefaultConstruct)
{
    data = 0;
    capacity = 0;
    count = 0;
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
        Directory::ObjectReference *entry = directory->references.data[i];
        if (destroy)
            entry->vf04();
        entry->archive = 0;
        entry->position = 0;
    }
    Directory *current = directory;
    FxArray<Directory::ObjectReference *> *references = &current->references;
    Directory::ObjectReference **data = references->data;
    static_cast<Directory::ObjectReference **volatile &>(references->data) = 0;
    unsigned capacity = static_cast<volatile unsigned &>(references->capacity);
    references->capacity = 0;
    references->count = 0;
    FxFree(data, capacity * sizeof(*data));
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

static __forceinline void ReadNameVersion(FxArchive &archive, VersionSlot &slot)
{
    if (archive.version < 1700 && archive.IsLoading())
    {
        slot.raw = 0;
        archive.operator<<(slot.value);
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
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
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

static __forceinline void CopyArchiveNameEntry(FxArchive::NameEntry *destination, const FxArchive::NameEntry &source)
{
    new (destination) FxArchive::NameEntry(&source);
}

// FUNCTION: 0x00A0EB00
template <> void FxArray<FxArchive::NameEntry>::PushBack(const FxArchive::NameEntry &value)
{
    if (count >= capacity)
    {
        unsigned n;
        FxArray tmp(capacity, n);
        for (; tmp.count < count; ++tmp.count)
        {
            _ReadWriteBarrier();
            CopyArchiveNameEntry(&tmp.data[tmp.count], data[tmp.count]);
        }
        ConstructArchiveNameEntry(&tmp.data[tmp.count], value);
        FxArchive::NameEntry *p = data;
        (FxArchive::NameEntry *volatile &)data = tmp.data;
        (FxArchive::NameEntry *volatile &)tmp.data = p;
        unsigned c = capacity;
        (unsigned volatile &)capacity = n;
        (unsigned volatile &)tmp.capacity = c;
        unsigned s = count;
        count = tmp.count + 1;
        tmp.count = s;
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
    FxArchive *archive = &stream;
    VersionSlot i;
    unsigned version = (volatile unsigned &)archive->version;
    if (version < 0x6a4 && (archive->mode == 0 || archive->mode == 1))
    {
        i.raw = 0;
        archive->operator<<(i.value);
    }

    unsigned length;
    unsigned offset = 0;
    length = count;
    archive->operator<<(length);
    VersionSlot newCapacity;
    if (archive->IsSaving())
    {
        for (i.raw = 0; i.raw < length; ++i.raw)
        {
            FxArchive::NameEntry *element = data + offset;
            ReadNameVersion(stream, newCapacity);
            element->text.Serialize(archive);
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
            p->text.Serialize(archive);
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

static __forceinline void CopyClassVersion(FxArchive::ClassVersion *destination, const FxArchive::ClassVersion &source)
{
    new (destination) FxArchive::ClassVersion(&source);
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
            CopyClassVersion(replacement.data + replacement.count, data[replacement.count]);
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
int FxArchive::AddName(const FxString *text)
{
    int result = -1;
    if (text)
    {
        result = directory->names.entries.FindText(const_cast<FxString &>(*text));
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
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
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

// FUNCTION: 0x00A0F1E0
FxArchive &FxArchive::ClassVersions::Serialize(FxArchive &originalStream)
{
    FxArchive *stream = &originalStream;
    unsigned i;
    unsigned count = 0;
    if (stream->mode == 4 || stream->mode == 2 || stream->mode == 3)
        count = NumUsedBuckets();
    stream->operator<<(count);
    bool saving = stream->mode == 4 || stream->mode == 2 || stream->mode == 3;
    if (saving)
    {
        for (i = 0; i < 128; ++i)
        {
            if (buckets[i].count)
            {
                stream->operator<<(i);
                FxArray<ClassVersion> &bucket = buckets[i];
                unsigned length = bucket.count;
                stream->operator<<(length);
                ClassVersion *entry = bucket.data;
                ClassVersion *end = entry + bucket.count;
                for (; entry != end; ++entry)
                {
                    FxArchive *entryArchive = entry->name.Serialize(&originalStream);
                    FUN_00A0DF50(*entryArchive, entry->version);
                    if (entryArchive->progressCallback)
                    {
                        entryArchive->bytesProcessed += 2;
                        float progress = static_cast<float>(entryArchive->bytesProcessed) / entryArchive->totalBytes;
                        entryArchive->progress = progress;
                        if (progress - entryArchive->lastProgress >= entryArchive->progressInterval)
                        {
                            entryArchive->progressCallback(progress);
                            entryArchive->lastProgress = entryArchive->progress;
                        }
                    }
                }
            }
        }
    }

    if (!saving && (stream->mode == 0 || stream->mode == 1))
    {
        for (i = 0; i < count; ++i)
        {
            unsigned index = 0;
            unsigned length;
            stream->operator<<(index);
            length = 0;
            stream->operator<<(length);
            for (unsigned j = 0; j < length; ++j)
            {
                ClassVersion entry;
                FxArchive *entryArchive = entry.name.Serialize(stream);
                FUN_00A0DF50(*entryArchive, entry.version);
                if (entryArchive->progressCallback)
                {
                    entryArchive->bytesProcessed += 2;
                    float progress = static_cast<float>(entryArchive->bytesProcessed) / entryArchive->totalBytes;
                    entryArchive->progress = progress;
                    if (progress - entryArchive->lastProgress >= entryArchive->progressInterval)
                    {
                        entryArchive->progressCallback(progress);
                        entryArchive->lastProgress = entryArchive->progress;
                    }
                }
                buckets[index].PushBack(entry);
            }
        }
    }

    if (stream->mode == 0 || stream->mode == 1)
    {
        this->count = 0;
        removed = 0;
        collisions = 0;
        hits = 0;
    }
    return *stream;
}

// FUNCTION: 0x00A0F490
void FxArchive::NameDirectory::CacheClassVersion(const char *name)
{
    FxClass *type;
    {
        FxName key(name);
        type = FUN_00A0DBC0(key);
    }
    VersionSlot version;
    version.raw = type->GetCurrentVersion();
    versions.Insert(name, version.value);
}

// FUNCTION: 0x00A0F520
unsigned short FxArchive::SerializeClassVersion(const char *name, unsigned int update, unsigned short value)
{
    VersionSlot local;
    local.raw = 0;
    if (version >= 0x6a4)
    {
        if (mode == 4 || mode == 2 || mode == 3)
        {
            if ((unsigned char)update)
            {
                update = value;
                directory->names.versions.Insert(name, *reinterpret_cast<const unsigned short *>(&update));
            }
            else
            {
                directory->names.CacheClassVersion(name);
            }
        }
        update = 0;
        directory->names.versions.Find(name, *reinterpret_cast<unsigned short *>(&update));
        update = (unsigned short)update;
        return update;
    }
    operator<<(local.value);
    return local.value;
}

// FUNCTION: 0x00A0F5C0
void FxArchive::ClassVersions::Clear()
{
    for (unsigned int i = 0; i < 128; ++i)
    {
        FxArray<ClassVersion> &bucket = buckets[i];
        ClassVersion *data = (ClassVersion *volatile &)bucket.data;
        (ClassVersion *volatile &)bucket.data = 0;
        unsigned int capacity = (volatile unsigned int &)bucket.capacity;
        (volatile unsigned int &)bucket.capacity = 0;
        unsigned int count = (volatile unsigned int &)bucket.count;
        (volatile unsigned int &)bucket.count = 0;
        ClassVersion *end = data + count;
        for (ClassVersion *item = data; item != end; ++item)
            if (item)
                item->~ClassVersion();
        FxFree(data, capacity * sizeof(ClassVersion));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

// FUNCTION: 0x00A0F650
FxArchive &operator<<(FxArchive &archive, FxArchive::NameDirectory &directory)
{
    VersionSlot version;
    version.raw = 1;
    archive.operator<<(version.value);
    if (version.value >= 1)
        directory.versions.Serialize(archive);
    directory.entries.Serialize(archive).operator<<(directory.numObjects);
    if (archive.IsLoading())
        directory.InternNames();
    return archive;
}

// FUNCTION: 0x00A0F6B0
FxArchive::ClassVersions::~ClassVersions()
{
    Clear();
}

__forceinline FxArchive::ClassVersions::ClassVersions() : count(0), removed(0), collisions(0), hits(0)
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
    new (directory = static_cast<Directory *>(FxAlloc(sizeof(Directory)))) Directory;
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
        operator<<(tag[0]);
        operator<<(tag[1]);
        operator<<(tag[2]);
        operator<<(tag[3]);
        operator<<(version);
        operator<<(licenseeNameLength);
        SerializeBytes(licenseeName, licenseeNameLength);
        operator<<(licenseeProjectNameLength);
        SerializeBytes(licenseeProjectName, licenseeProjectNameLength);
        operator<<(reinterpret_cast<unsigned &>(licenseeVersion));
        totalBytes = 0.0f;
        _ReadWriteBarrier();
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
        operator<<(tag[0]);
        operator<<(tag[1]);
        operator<<(tag[2]);
        operator<<(tag[3]);

        if ((tag[0] == 'F' && tag[1] == 'A' && tag[2] == 'C') || (tag[0] == 'B' && tag[1] == 'I' && tag[2] == 'O'))
        {
            if (tag[3] != 'E' && tag[3] != 'B')
                goto invalidTag;
            if (tag[3] == 'E')
                byteOrder = 0;
            else
                byteOrder = 1;

            operator<<(version);
            if (version > FUN_00A09F70())
            {
                store->vf0C();
                totalBytes = 0.0f;
                _ReadWriteBarrier();
                active = store->vfunction1();
                return;
            }

            if (version < 1700)
            {
                VersionSlot legacyVersion;
                legacyVersion.raw = 0;
                operator<<(legacyVersion.value);
            }
            operator<<(licenseeNameLength);
            licenseeName = static_cast<char *>(OC3Ent::Face::FxAlloc(licenseeNameLength + 1));
            SerializeBytes(licenseeName, licenseeNameLength);
            licenseeName[licenseeNameLength] = 0;

            if (version < 1700)
            {
                VersionSlot legacyVersion;
                legacyVersion.raw = 0;
                operator<<(legacyVersion.value);
            }
            operator<<(licenseeProjectNameLength);
            licenseeProjectName = static_cast<char *>(OC3Ent::Face::FxAlloc(licenseeProjectNameLength + 1));
            SerializeBytes(licenseeProjectName, licenseeProjectNameLength);
            licenseeProjectName[licenseeProjectNameLength] = 0;

            operator<<(reinterpret_cast<unsigned &>(licenseeVersion));
            if (version >= 1600)
            {
                *this << directory->names;
                directory->objects.Reserve(directory->names.numObjects);
            }
            goto updateStatus;
        }
        else
        {
        invalidTag:
            store->vf0C();
        }
    }
    else
    {
        store->vf0C();
    }
    totalBytes = 0.0f;
    _ReadWriteBarrier();
updateStatus:
    active = store->vfunction1();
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
    if (directory)
        directory->~Directory();
    FxFree(directory, sizeof(*directory));
    static_cast<Directory *volatile &>(directory) = 0;
    FxArchiveStore *stream = static_cast<FxArchiveStore *volatile &>(store);
    if (stream)
    {
        unsigned size = stream->GetKind();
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
            if (a && (p = ((FxArchive * *volatile &)a->data)[i]) != 0)
            {
                p->DiscardObjects(destroy);
                p->Close();
                OC3Ent::Face::FxFree(p, sizeof(*p));
                ((FxArchive * *volatile &)g_fxArchiveRegistry->data)[i] = 0;
                a = g_fxArchiveRegistry;
            }
        }
        FxArchive **p = (FxArchive * *volatile &)a->data;
        (FxArchive * *volatile &)a->data = 0;
        unsigned n = (volatile unsigned int &)a->capacity;
        a->capacity = 0;
        (volatile unsigned int &)a->count = 0;
        OC3Ent::Face::FxFree(p, n * 4);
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
