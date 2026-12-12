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

template <> __declspec(noalias) void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &);

FxList<FxRefString *> *g_fxNameList;
FxUnknown_00A09060 g_fxNameHashTable;

static inline FxListNode<FxRefString *> *InsertName(FxList<FxRefString *> *list, FxListNode<FxRefString *> *position,
                                                    FxRefString *value)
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
FxName::FxName() : entry(0)
{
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

static inline void SerializeBuffer(FxArchive &archive, void *data, unsigned int length)
{
    if (archive.active)
    {
        if (archive.IsSaving())
            archive.store->vf14(data, length);
        else
            archive.store->vfunction5(data, length);
    }
}

// FUNCTION: 0x00A08C00
void FxArchive::SerializeBytes(void *buffer, unsigned int count)
{
    SerializeBuffer(*this, buffer, count);
}

// FUNCTION: 0x00A08C30
template <> void FxList<FxRefString *>::RemoveAll(FxRefString *const &value)
{
    if (head)
    {
        FxListNode<FxRefString *> *cur = head->next;
        while (cur != head)
        {
            if (cur->element == value)
            {
                FxListNode<FxRefString *> *node = cur;
                cur = cur->next;
                node->prev->next = node->next;
                node->next->prev = node->prev;
                FxFree(node, sizeof(*node));
                --count;
            }
            else
            {
                cur = cur->next;
            }
        }
    }
}

template <> inline FxArrayBase<char>::FxArrayBase(const FxArrayBase &src, CopyContents)
{
    CopyFxStringBuffer(*this, src);
}

// FUNCTION: 0x00A08C90 OC3Ent::Face::FxArrayBase<char>::FxArrayBase
template FxArrayBase<char>::FxArrayBase(const FxArrayBase &);

// The string contains only its buffer, so this copy constructor folds with the buffer copy.
FxString::FxString(const FxArrayBase<char> &source) : buf(source, FxArrayBase<char>::CopyContents())
{
}

// FUNCTION: 0x00A08CF0
FxString &FxString::operator=(const FxString &source)
{
    FxArrayBase<char> pending(source.buf);
    buf.Swap(pending);
    return *this;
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

} // namespace Face
} // namespace OC3Ent

// FUNCTION: 0x00A08D30
bool FUN_00A08D30(OC3Ent::Face::FxString &a, OC3Ent::Face::FxString &b)
{
    unsigned int count = a.buf.length;
    if (count == b.buf.length)
    {
        const char *rhs = TerminatedString(b);
        return std::char_traits<char>::compare(TerminatedString(a), rhs, count) == 0;
    }
    return false;
}

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A08DE0
bool operator==(const FxString &lhs, const char *text)
{
    if (text && lhs.buf.length == strlen(text))
    {
        unsigned int count = lhs.buf.length;
        return std::char_traits<char>::compare(const_cast<FxString &>(lhs).c_str(), text, count) == 0;
    }
    return false;
}

template <class Char> static inline void SaveCharacters(FxArchive &archive, Char *data, unsigned int length)
{
    if (sizeof(Char) > 1)
    {
        FxArrayBase<char> bytes(length);
        for (unsigned int i = 0; i < length; ++i)
            bytes.data[i] = static_cast<char>(data[i]);
        SerializeBuffer(archive, bytes.data, length);
    }
    else
    {
        SerializeBuffer(archive, data, length);
    }
}

// Serializes the string length and bytes, then terminates the buffer on load.
// FUNCTION: 0x00A08E60
FxArchive *FxString::Serialize(FxArchive *ar)
{
    FxArchive &archive = *ar;
    unsigned short version = 1;
    if (archive.GetArchiveVersion() < 0x6a4 && archive.IsLoading())
        archive << version;

    unsigned int length = buf.length;
    archive << length;
    if (archive.IsSaving())
    {
        SaveCharacters(archive, buf.data, length);
    }
    else
    {
        {
            FxArrayBase<char> temp(length + 1);
            SerializeBuffer(archive, temp.data, length);
            temp.length = length;
            temp.Swap(buf);
        }
        buf.data[buf.length] = 0;
    }
    return ar;
}

// FUNCTION: 0x00A08FE0
bool FxName::operator==(const char *volatile text) const
{
    FxRefString **slot = entry;
    if (!slot)
    {
        FxRefString **replacement = NullName.entry;
        if (entry == slot)
            entry = replacement;
        slot = replacement;
    }
    const char *argument = text;
    FxRefString *value = *slot;
    return value->string == argument;
}

// FUNCTION: 0x00A09010
const char *FxName::GetCString()
{
    if (!entry)
        entry = NullName.entry;
    return TerminatedString((*entry)->string);
}

static __forceinline unsigned int NameBucket(const char *text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    return hash & 0xfff;
}

// FUNCTION: 0x00A09060
bool FxUnknown_00A09060::Find(const char *text, FxRefString **&out)
{
    FxArray<Entry> *bucket = &buckets[NameBucket(text)];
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

// FUNCTION: 0x00A09160
template <> void FxArray<FxUnknown_00A09060::Entry>::Remove(unsigned int index)
{
    FxUnknown_00A09060::Entry *current = data + index;
    if (current != data + count - 1)
    {
        const FxUnknown_00A09060::Entry *next = current;
        do
        {
            const FxUnknown_00A09060::Entry *source = next + 1;
            if (current != source)
            {
                {
                    FxString replacement(source->text);
                    current->text.buf.Swap(replacement.buf);
                }
                current->slot = source->slot;
            }
            ++current;
            ++next;
        } while (current != data + count - 1);
    }
    --count;
    FxUnknown_00A09060::Entry *last = data + count;
    if (last)
        last->~Entry();
    last = data + count;
    memset(last, 0, sizeof(*last));
}

// Inserts a string and value into a hash bucket when the string is absent.
// FUNCTION: 0x00A09250
bool FxUnknown_00A09060::Insert(const char *text, FxRefString **const &slot)
{
    FxArray<Entry> *b = &buckets[NameBucket(text)];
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
    FxArray<Entry> *bucket = &buckets[NameBucket(text)];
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
void FxName::SetName(const char *text)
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
    const bool success = g_fxNameHashTable.Find(buffer, found);
    if (success && found)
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

static __forceinline void ReleaseName(FxRefString **&entry)
{
    FxRefString *value = *entry;
    FxRefString *key = value;
    if (value && value->referenceCount == 1)
    {
        g_fxNameHashTable.Remove(TerminatedString(value->string));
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

// Serializes an interned name: saving writes the index of its string in the
// archive's name directory; loading reads that index back (archives before
// FxName version 1 hold the string itself).
// FUNCTION: 0x00A09630
FxArchive &__cdecl operator<<(FxArchive &arc, FxName &n)
{
    unsigned short version = arc.SerializeClassVersion("FxName", 1, 1);
    if (arc.IsSaving())
    {
        FxString text;
        if (n.entry)
            text = (*n.entry)->string;
        unsigned int index = arc.AddName(&text);
        arc << index;
    }
    else
    {
        if (n.entry)
            ReleaseName(n.entry);
        if (version < 1)
        {
            FxString text;
            text.Serialize(&arc);
            n.SetName(TerminatedString(text));
        }
        else
        {
            unsigned int index = static_cast<unsigned int>(-1);
            arc << index;
            n.entry = arc.GetNameTableEntry(index);
            if (n.entry)
                ++(*n.entry)->referenceCount;
        }
    }
    return arc;
}

// FUNCTION: 0x00A09850
void FxUnknown_00A09060::Clear()
{
    for (unsigned int i = 0; i < 4096; ++i)
    {
        FxArray<Entry> &bucket = buckets[i];
        FxArrayStorage<Entry> old;
        old.data = 0;
        old.capacity = 0;
        old.count = 0;
        FxSwap(bucket.data, old.data);
        FxSwap(bucket.capacity, old.capacity);
        FxSwap(bucket.count, old.count);
        Entry *end = old.data + old.count;
        for (Entry *item = old.data; item != end; ++item)
            if (item)
                item->~Entry();
        FxFree(old.data, old.capacity * sizeof(Entry));
    }
    count = 0;
    removed = 0;
    collisions = 0;
    hits = 0;
}

// FUNCTION: 0x00A098E0
FxName::FxName(const char *text) : entry(0)
{
    SetName(text);
}

// FUNCTION: 0x00A09900
FxName &FxName::operator=(const char *text)
{
    if (entry)
        ReleaseName(entry);
    SetName(text);
    return *this;
}

// FUNCTION: 0x00A099C0
FxName &FxName::operator=(const FxName &other)
{
    if (this != &other)
    {
        if (entry)
            ReleaseName(entry);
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
        ReleaseName(entry);
}

// FUNCTION: 0x00A09B50
void FUN_00A09B50()
{
    if (!g_fxNameList)
    {
        g_fxNameList = static_cast<FxList<FxRefString *> *>(FxAlloc(sizeof(*g_fxNameList)));
        if (g_fxNameList)
            new (g_fxNameList) FxList<FxRefString *>;
        FxName::NullName = "";
        FxAnimGroup::Default = "Default";
        FxActor::defaultActorName = "NewActor";
    }
}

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

FxName FxName::NullName(FxName::kNullName);

} // namespace Face
} // namespace OC3Ent
