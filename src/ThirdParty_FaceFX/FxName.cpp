#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxRefString.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include <iosfwd>
#include <new>
#include <string.h>

namespace OC3Ent
{
namespace Face
{

FxList<FxRefString *> *g_fxNameList;
FxUnknown_00A09060 g_fxNameHashTable;

static __forceinline FxListNode<FxRefString *> *InsertName(FxList<FxRefString *> *list,
                                                           FxListNode<FxRefString *> *position, FxRefString *value)
{
    FxListNode<FxRefString *> *node = static_cast<FxListNode<FxRefString *> *>(FxAlloc(sizeof(*node)));
    FxListNode<FxRefString *> *previous = position->prev;
    if (node)
    {
        node->element = value;
        node->next = position;
        node->prev = previous;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++list->count;
    return node;
}

// FUNCTION: 0x00A08BA0
FxName::FxName()
{
    entry = 0;
    entry = NullName.entry;
    if (entry)
        ++(*entry)->referenceCount;
}

// FUNCTION: 0x00A08BC0
FxName::FxName(const FxName &other) : entry(other.entry)
{
    if (entry)
        ++(*entry)->referenceCount;
}

// FUNCTION: 0x00A08BE0
FxString &FxName::GetAsString()
{
    if (!entry)
        entry = NullName.entry;
    return (*entry)->string;
}

// FUNCTION: 0x00A08C00
void FxArchive::SerializeBytes(void *buffer, unsigned int count)
{
    if (!active)
        return;
    bool saving = mode == 4 || mode == 2 || mode == 3;
    if (saving)
        store->vf14(buffer, count);
    else
        store->vfunction5(buffer, count);
}

// FUNCTION: 0x00A08C30
template <> void FxList<FxRefString *>::RemoveAll(FxRefString *const &value)
{
    if (head)
    {
        FxListNode<FxRefString *> *node = head->next;
        while (node != head)
        {
            if (node->element == value)
            {
                FxListNode<FxRefString *> *toRemove = node;
                node = node->next;
                toRemove->prev->next = toRemove->next;
                toRemove->next->prev = toRemove->prev;
                FxFree(toRemove, sizeof(*toRemove));
                --count;
            }
            else
            {
                node = node->next;
            }
        }
    }
}

} // namespace Face
} // namespace OC3Ent

template <class T> __forceinline OC3Ent::Face::FxArrayBase<T>::FxArrayBase(const FxArrayBase &src, CopyContents)
{
    CopyFxStringBuffer(*this, src);
}

// FUNCTION: 0x00A08C90 OC3Ent::Face::FxArrayBase<char>::FxArrayBase
template OC3Ent::Face::FxArrayBase<char>::FxArrayBase(const FxArrayBase &);

// The string contains only its buffer, so this copy constructor folds with the buffer copy.
OC3Ent::Face::FxString::FxString(const FxArrayBase<char> &source) : buf(source, FxArrayBase<char>::CopyContents())
{
}

// FUNCTION: 0x00A08CF0
OC3Ent::Face::FxString &OC3Ent::Face::FxString::operator=(const FxString &source)
{
    FxArrayBase<char> pending(source.buf);
    char *oldData = static_cast<char *volatile &>(buf.data);
    buf.data = pending.data;
    unsigned oldSize = buf.size;
    buf.size = pending.size;
    buf.length = pending.length;
    pending.data = oldData;
    pending.size = oldSize;
    return *this;
}

// FUNCTION: 0x00A08D30
bool FUN_00A08D30(OC3Ent::Face::FxString &a, OC3Ent::Face::FxString &b)
{
    unsigned int count = a.buf.length;
    if (count == b.buf.length)
    {
        if (!b.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = b.buf.data;
            b.buf.data = p;
            unsigned int capacity = b.buf.size;
            b.buf.size = 16;
            (volatile unsigned &)b.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        b.buf.data[b.buf.length] = 0;
        char *data = b.buf.data;
        if (!a.buf.data)
        {
            char *p = (char *)OC3Ent::Face::FxAlloc(16);
            char *old = a.buf.data;
            a.buf.data = p;
            unsigned int capacity = a.buf.size;
            a.buf.size = 16;
            (volatile unsigned &)a.buf.length = 0;
            OC3Ent::Face::FxFree(old, capacity);
        }
        a.buf.data[a.buf.length] = 0;
        return !std::char_traits<char>::compare(a.buf.data, data, (volatile unsigned &)count);
    }
    return false;
}

// FUNCTION: 0x00A08DE0
bool OC3Ent::Face::operator==(const OC3Ent::Face::FxString &lhs, const char *text)
{
    OC3Ent::Face::FxString &value = const_cast<OC3Ent::Face::FxString &>(lhs);
    if (text && value.buf.length == strlen(text))
    {
        unsigned int count = value.buf.length;
        if (!value.buf.data)
        {
            void *p = OC3Ent::Face::FxAlloc(16);
            void *old = value.buf.data;
            value.buf.data = static_cast<char *>(p);
            unsigned int size = value.buf.size;
            (volatile unsigned &)value.buf.size = 16;
            (volatile unsigned &)value.buf.length = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        value.buf.data[value.buf.length] = 0;
        return std::char_traits<char>::compare(value.buf.data, text, count) == 0;
    }
    return false;
}

namespace OC3Ent
{
namespace Face
{

static __forceinline void SerializeBytes(FxArchive &archive, char *data, unsigned int length)
{
    if (archive.active)
    {
        if (archive.IsSaving())
            archive.store->vf14(data, length);
        else
            archive.store->vfunction5(data, length);
    }
}

template <class Char> static __forceinline void SaveCharacters(FxArchive &archive, Char *data, unsigned int length)
{
    if (sizeof(Char) > 1)
    {
        FxArrayBase<char> bytes(length);
        for (unsigned int i = 0; i < length; ++i)
            bytes.data[i] = static_cast<char>(data[i]);
        SerializeBytes(archive, bytes.data, length);
    }
    else
    {
        SerializeBytes(archive, reinterpret_cast<char *>(data), length);
    }
}

// Serializes the string length and bytes, then terminates the buffer on load.
// FUNCTION: 0x00A08E60
FxArchive *FxString::Serialize(FxArchive *ar)
{
    FxArchive &archive = *ar;
    unsigned short version = 1;
    if (archive.GetArchiveVersion() < 0x6a4 && archive.IsLoading())
        archive.operator<<(version);

    unsigned int length = buf.length;
    archive.operator<<(length);
    if (archive.IsSaving())
    {
        SaveCharacters(archive, buf.data, length);
    }
    else
    {
        {
            FxArrayBase<char> temp(length + 1);
            SerializeBytes(archive, temp.data, length);
            temp.length = length;
            temp.Swap(buf);
        }
        buf.data[buf.length] = 0;
    }
    return ar;
}

// FUNCTION: 0x00A08FE0
bool OC3Ent::Face::FxName::operator==(const char *text) const
{
    FxRefString **value = entry;
    if (!value)
    {
        FxRefString **replacement = NullName.entry;
        if (entry == value)
            entry = replacement;
        value = replacement;
    }
    const char *argument = (const char *volatile &)text;
    FxRefString *entry = *(FxRefString *volatile *)value;
    return entry->string == argument;
}

// FUNCTION: 0x00A09010
const char *FxName::GetCString()
{
    if (!entry)
        entry = NullName.entry;
    FxString *s = &(*entry)->string;
    if (s->buf.data == 0)
    {
        void *fresh = FxAlloc(0x10);
        void *old = s->buf.data;
        s->buf.data = (char *)fresh;
        unsigned int size = s->buf.size;
        s->buf.size = 0x10;
        *(volatile unsigned int *)&s->buf.length = 0;
        FxFree(old, size);
    }
    char *data = s->buf.data;
    data[*(volatile unsigned int *)&s->buf.length] = 0;
    return s->buf.data;
}

template <> __declspec(noalias) void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &);

// FUNCTION: 0x00A09060
bool FxUnknown_00A09060::Find(const char *text, FxRefString **&out)
{
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *bucket = &buckets[hash & 0xfff];
    Entry *p = bucket->data;
    Entry *end = p + bucket->count;
    while (p != end)
    {
        if (p->text == text)
        {
            ++hits;
            out = p->slot;
            return true;
        }
        ++p;
    }
    return false;
}

// FUNCTION: 0x00A09100
void ConstructInternedNameEntry(FxUnknown_00A09060::Entry *storage, const FxUnknown_00A09060::Entry *source)
{
    new (storage) FxUnknown_00A09060::Entry(*source);
}

static __forceinline void AssignInternedName(FxUnknown_00A09060::Entry *destination,
                                             const FxUnknown_00A09060::Entry *source)
{
    if (destination != source)
    {
        unsigned int capacity;
        char *data;
        if (!source->text.buf.length)
        {
            capacity = 0;
            data = 0;
        }
        else
        {
            capacity = source->text.buf.length + 1;
            data = capacity == 0 ? 0 : static_cast<char *>(FxAlloc(capacity));
        }
        memcpy(data, source->text.buf.data, source->text.buf.length);
        unsigned int length = source->text.buf.length;
        if (length)
            data[length] = 0;
        char *oldData = destination->text.buf.data;
        static_cast<char *volatile &>(destination->text.buf.data) = data;
        unsigned int oldCapacity = static_cast<volatile unsigned &>(destination->text.buf.size);
        destination->text.buf.size = capacity;
        static_cast<volatile unsigned &>(destination->text.buf.length) = length;
        FxFree(oldData, oldCapacity);
        destination->slot = source->slot;
    }
}

// FUNCTION: 0x00A09160
template <> void FxArray<FxUnknown_00A09060::Entry>::Remove(unsigned int index)
{
    FxUnknown_00A09060::Entry *current = data + index;
    if (current != data + count - 1)
    {
        const FxUnknown_00A09060::Entry *next = current;
        do
        {
            AssignInternedName(current, next + 1);
            ++current;
            ++next;
        } while (current != data + count - 1);
    }
    --count;
    FxUnknown_00A09060::Entry *last = data + count;
    if (last)
        last->text.~FxString();
    last = data + count;
    memset((void *)last, 0, sizeof(*last));
}

// Inserts a string and value into a hash bucket when the string is absent.
// FUNCTION: 0x00A09250
bool FxUnknown_00A09060::Insert(const char *text, FxRefString **const &slot)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *b = &buckets[hash & 0xfff];
    Entry *p = b->data;
    Entry *end = p + b->count;
    for (;;)
    {
        if (p == end)
            break;
        if (p->text == text)
        {
            ++hits;
            return false;
        }
        ++p;
    }
    if (b->count)
        ++collisions;
    ++count;
    FxString str(text, 0xffffffff);
    Entry entry(str, slot);
    b->PushBack(entry);
    return true;
}

// FUNCTION: 0x00A09390
bool FxUnknown_00A09060::Remove(const char *text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxArray<Entry> *bucket = &buckets[hash & 0xfff];
    Entry *item = bucket->data;
    Entry *end = item + bucket->count;
    while (item != end)
    {
        if (item->text == text)
        {
            ++removed;
            bucket->Remove(item - bucket->data);
            return true;
        }
        ++item;
    }
    return false;
}

// FUNCTION: 0x00A09440 OC3Ent::Face::FxArray<OC3Ent::Face::FxUnknown_00A09060::Entry>::`default constructor closure'
// The bucket array's destructor, out of line for __ehvec_dtor in ~FxUnknown_00A09060 (0x00A09D00); the
// other 16-byte entry arrays' destructors fold into it.
// FUNCTION: 0x00A09450 OC3Ent::Face::FxArray<OC3Ent::Face::FxUnknown_00A09060::Entry>::~FxArray

// FUNCTION: 0x00A09490
void OC3Ent::Face::FxName::SetName(const char *text)
{
    char buffer[512];
    unsigned end = 0, i = 0;
    const char *src = text;
    char *dst = buffer;
    do
    {
        if (!*src)
        {
            end = i;
            break;
        }
        if (*src == '|')
            *dst = '_';
        else if (*src == '"')
            *dst = '\'';
        else
            *dst = *src;
        ++i;
        ++src;
        ++dst;
    } while (i < sizeof(buffer));

    buffer[end] = 0;
    FxRefString **found = 0;
    const unsigned char success = g_fxNameHashTable.Find(buffer, found);
    if (success != 0U && found)
    {
        entry = found;
    }
    else
    {
        FxRefString *value = new FxRefString(buffer);
        FxListNode<FxRefString *> *node = InsertName(g_fxNameList, g_fxNameList->End().node, value);
        entry = &node->element;
        g_fxNameHashTable.Insert(buffer, entry);
    }
    ++(*entry)->referenceCount;
}

static __forceinline const char *TerminatedString(FxString &s)
{
    if (!s.buf.data)
    {
        FxArrayBase<char> temp(16);
        s.buf.Swap(temp);
    }
    s.buf.data[s.buf.length] = 0;
    return s.buf.data;
}

static __forceinline void ReleaseNameKeyed(FxName *name, FxRefString *value, FxRefString *&key)
{
    key = value;
    if (value && value->referenceCount == 1)
    {
        g_fxNameHashTable.Remove(TerminatedString(value->string));
        g_fxNameList->RemoveAll(key);
        name->entry = 0;
    }
    if (--value->referenceCount == 0)
    {
        unsigned int size = value->vf00()->GetSize();
        value->~FxRefString();
        FxFree(value, size);
    }
}

// Serializes an interned name: saving writes the index of its string in the
// archive's name directory; loading reads that index back (archives before
// FxName version 1 hold the string itself).
// FUNCTION: 0x00A09630
FxArchive &__cdecl operator<<(FxArchive &arc, FxName &n)
{
    FxArchive *archive = &arc;
    FxName *name = &n;
    union {
        FxRefString *key;
        unsigned int index;
    } loaded;
    union {
        unsigned int version;
        unsigned int index;
    } serial;

    serial.version = archive->SerializeClassVersion("FxName", 1, 1);
    if (archive->IsSaving())
    {
        FxString text;
        if (name->entry)
            text.operator=((*name->entry)->string);
        serial.index = archive->AddName(&text);
        archive->operator<<(serial.index);
    }
    else
    {
        if (name->entry)
            ReleaseNameKeyed(name, *name->entry, loaded.key);
        if (static_cast<unsigned short>(serial.version) < 1)
        {
            FxString text;
            text.Serialize(archive);
            name->SetName(TerminatedString(text));
        }
        else
        {
            loaded.index = static_cast<unsigned int>(-1);
            archive->operator<<(loaded.index);
            name->entry = archive->GetNameTableEntry(loaded.index);
            if (name->entry)
                ++(*name->entry)->referenceCount;
        }
    }
    return *archive;
}

// FUNCTION: 0x00A09850
void FxUnknown_00A09060::Clear()
{
    for (unsigned int i = 0; i < 4096; ++i)
    {
        FxArray<Entry> &bucket = buckets[i];
        Entry *data = (Entry *volatile &)bucket.data;
        (Entry *volatile &)bucket.data = 0;
        unsigned int capacity = (volatile unsigned int &)bucket.capacity;
        (volatile unsigned int &)bucket.capacity = 0;
        unsigned int count = (volatile unsigned int &)bucket.count;
        (volatile unsigned int &)bucket.count = 0;
        Entry *end = data + count;
        for (Entry *item = data; item != end; ++item)
            if (item)
                item->~Entry();
        FxFree(data, capacity * sizeof(Entry));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

// FUNCTION: 0x00A098E0
FxName::FxName(const char *text)
{
    entry = 0;
    SetName(text);
}

// FUNCTION: 0x00A09900
FxName &FxName::operator=(const char *text)
{
    if (entry)
    {
        FxRefString *value = *entry;
        FxRefString *key = value;
        if (value && value->referenceCount == 1)
        {
            FxString &str = value->string;
            if (!str.buf.data)
            {
                char *buffer = static_cast<char *>(FxAlloc(16));
                char *old = str.buf.data;
                str.buf.data = buffer;
                unsigned int capacity = str.buf.size;
                str.buf.size = 16;
                (volatile unsigned int &)str.buf.length = 0;
                FxFree(old, capacity);
            }
            str.buf.data[str.buf.length] = 0;
            g_fxNameHashTable.Remove(str.buf.data);
            g_fxNameList->RemoveAll(key);
            entry = 0;
        }
        if (--value->referenceCount == 0)
        {
            unsigned int size = value->vf00()->GetSize();
            value->~FxRefString();
            FxFree(value, size);
        }
    }
    SetName(text);
    return *this;
}

// FUNCTION: 0x00A099C0
FxName &FxName::operator=(const FxName &other)
{
    if (this != &other)
    {
        if (entry)
        {
            FxRefString *value = *entry;
            FxRefString *key = value;
            if (value && value->referenceCount == 1)
            {
                FxString &str = value->string;
                if (!str.buf.data)
                {
                    char *buffer = static_cast<char *>(FxAlloc(16));
                    char *old = str.buf.data;
                    str.buf.data = buffer;
                    unsigned int capacity = str.buf.size;
                    str.buf.size = 16;
                    (volatile unsigned int &)str.buf.length = 0;
                    FxFree(old, capacity);
                }
                str.buf.data[str.buf.length] = 0;
                g_fxNameHashTable.Remove(str.buf.data);
                g_fxNameList->RemoveAll(key);
                entry = 0;
            }
            if (--value->referenceCount == 0)
            {
                unsigned int size = value->vf00()->GetSize();
                value->~FxRefString();
                FxFree(value, size);
            }
        }
        entry = other.entry;
        if (entry)
            ++(*entry)->referenceCount;
    }
    return *this;
}

// FUNCTION: 0x00A09A90
FxName::~FxName()
{
    if (g_fxNameList && entry)
    {
        FxRefString *value = *entry;
        FxRefString *key = value;
        if (value && value->referenceCount == 1)
        {
            FxString &str = value->string;
            if (!str.buf.data)
            {
                char *buffer = static_cast<char *>(FxAlloc(16));
                char *old = str.buf.data;
                str.buf.data = buffer;
                unsigned int capacity = str.buf.size;
                str.buf.size = 16;
                (volatile unsigned int &)str.buf.length = 0;
                FxFree(old, capacity);
            }
            str.buf.data[str.buf.length] = 0;
            g_fxNameHashTable.Remove(str.buf.data);
            g_fxNameList->RemoveAll(key);
            entry = 0;
        }
        if (--value->referenceCount == 0)
        {
            unsigned int size = value->vf00()->GetSize();
            value->~FxRefString();
            FxFree(value, size);
        }
    }
}

// FUNCTION: 0x00A09B50
void FUN_00A09B50()
{
    if (!g_fxNameList)
    {
        g_fxNameList = static_cast<FxList<FxRefString *> *>(FxAlloc(sizeof(*g_fxNameList)));
        if (g_fxNameList)
            new (g_fxNameList) FxList<FxRefString *>;
        FxName::NullName.operator=("");
        FxAnimGroup::Default.operator=("Default");
        FxActor::defaultActorName.operator=("NewActor");
    }
}

template <> __declspec(noalias) FxList<FxRefString *>::Iterator FxList<FxRefString *>::Find(FxRefString *const &);

// Releases each distinct string once, clears duplicate references, and frees
// the name table.
// FUNCTION: 0x00A09BB0
void FUN_00A09BB0()
{
    g_fxNameHashTable.Clear();
    FxListNode<FxRefString *> *node = g_fxNameList->Begin().node;
    FxListNode<FxRefString *> *end = g_fxNameList->End().node;
    for (; node != end; node = node->next)
    {
        if (node->element)
        {
            FxRefString *key = node->element;
            key->~FxRefString();
            FxFree(node->element, sizeof(FxRefString));
            node->element = 0;
            FxListNode<FxRefString *> *found;
            while ((found = g_fxNameList->Find(key).node) != end)
                found->element = 0;
        }
    }

    FxList<FxRefString *> *list = g_fxNameList;
    FxListNode<FxRefString *> *head;
    if (g_fxNameList && (head = g_fxNameList->head))
    {
        node = head->next;
        if (node != head)
        {
            do
            {
                FxListNode<FxRefString *> *old = node;
                node = node->next;
                FxFree(old, sizeof(FxListNode<FxRefString *>));
            } while (node != list->head);
        }
        FxFree(list->head, sizeof(FxListNode<FxRefString *>));
        list->head = 0;
        list->count = 0;
    }
    FxFree(g_fxNameList, sizeof(FxList<FxRefString *>));
    g_fxNameList = 0;
    FxName::NullName.entry = 0;
    FxAnimGroup::Default.entry = 0;
    FxActor::defaultActorName.entry = 0;
}

// FUNCTION: 0x00A09D00
FxUnknown_00A09060::~FxUnknown_00A09060()
{
    Clear();
}

} // namespace Face
} // namespace OC3Ent

OC3Ent::Face::FxName OC3Ent::Face::FxName::NullName(OC3Ent::Face::FxName::kNullName);
