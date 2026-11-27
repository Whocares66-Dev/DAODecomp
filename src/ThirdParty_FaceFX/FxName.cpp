#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxRefString.h"

#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include <new>

bool FUN_00A08DE0(OC3Ent::Face::FxString& value, const char* text);

namespace OC3Ent {
namespace Face {

extern FxList<FxRefString*>* DAT_00C3FD28;
extern FxUnknown_00A09060 DAT_00C3FD30;

static __forceinline FxListNode<FxRefString*>* InsertName(FxList<FxRefString*>* list,
        FxListNode<FxRefString*>* position, FxRefString* value)
{
    FxListNode<FxRefString*>* node = static_cast<FxListNode<FxRefString*>*>(FxAlloc(sizeof(*node)));
    FxListNode<FxRefString*>* previous = position->prev;
    if (node) {
        node->element = value;
        node->next = position;
        node->prev = previous;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++list->count;
    return node;
}

static __forceinline void ReleaseName(FxRefString**& entry)
{
    FxRefString* value = *entry;
    FxRefString* key = value;
    if (value && value->unk4 == 1) {
        FxString& text = value->string;
        if (!text.buf.data) {
            char* buffer = static_cast<char*>(FxAlloc(16));
            char* old = text.buf.data;
            text.buf.data = buffer;
            unsigned int capacity = text.buf.size;
            text.buf.size = 16;
            (volatile unsigned int&)text.buf.length = 0;
            FxFree(old, capacity);
        }
        text.buf.data[text.buf.length] = 0;
        DAT_00C3FD30.Remove(text.buf.data);
        DAT_00C3FD28->RemoveAll(key);
        entry = 0;
    }
    if (--value->unk4 == 0) {
        unsigned int size = value->vf00()->GetSize();
        value->~FxRefString();
        FxFree(value, size);
    }
}

// FUNCTION: 0x00A08BA0
FxName::FxName()
{
    entry = 0;
    entry = NullName.entry;
    if (entry)
        ++(*entry)->unk4;
}

// FUNCTION: 0x00A08BC0
FxName::FxName(const FxName& other) : entry(other.entry)
{
    if (entry)
        ++(*entry)->unk4;
}

// FUNCTION: 0x00A08BE0
FxString& FxName::GetAsString()
{
    if (!entry)
        entry = NullName.entry;
    return (*entry)->string;
}

// FUNCTION: 0x00A08FE0
bool OC3Ent::Face::FxName::FUN_00A08FE0(const char* text) const
{
    FxRefString** value = entry;
    if (!value) {
        FxRefString** replacement = NullName.entry;
        if (entry == value)
            entry = replacement;
        value = replacement;
    }
    const char* argument = (const char* volatile&)text;
    FxRefString* entry = *(FxRefString* volatile*)value;
    return FUN_00A08DE0(entry->string, argument);
}

// FUNCTION: 0x00A09010
const char* FxName::GetCString() {
    if (!entry)
        entry = NullName.entry;
    FxString* s = &(*entry)->string;
    if (s->buf.data == 0) {
        void* fresh = FxAlloc(0x10);
        void* old = s->buf.data;
        s->buf.data = (char*)fresh;
        unsigned int size = s->buf.size;
        s->buf.size = 0x10;
        *(volatile unsigned int*)&s->buf.length = 0;
        FxFree(old, size);
    }
    char* data = s->buf.data;
    data[*(volatile unsigned int*)&s->buf.length] = 0;
    return s->buf.data;
}

// FUNCTION: 0x00A09490
void OC3Ent::Face::FxName::FUN_00A09490(const char* text) {
    char buffer[512];
    unsigned end = 0, i = 0;
    const char* src = text;
    char* dst = buffer;
    do {
        if (!*src) {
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
    FxRefString** found = 0;
    const unsigned char success = DAT_00C3FD30.Find(buffer, found);
    if (success != 0U && found) {
        entry = found;
    } else {
        FxRefString* value = new FxRefString(buffer);
        FxListNode<FxRefString*>* node = InsertName(DAT_00C3FD28, DAT_00C3FD28->End().node, value);
        entry = &node->element;
        DAT_00C3FD30.Insert(buffer, entry);
    }
    ++(*entry)->unk4;
}

// FUNCTION: 0x00A098E0
FxName::FxName(const char* text)
{
    entry = 0;
    FUN_00A09490(text);
}

// FUNCTION: 0x00A09900
FxName& FxName::FUN_00A09900(const char* text)
{
    if (entry)
        ReleaseName(entry);
    FUN_00A09490(text);
    return *this;
}

// FUNCTION: 0x00A099C0
FxName& FxName::operator=(const FxName& other)
{
    if (this != &other) {
        if (entry)
            ReleaseName(entry);
        entry = other.entry;
        if (entry)
            ++(*entry)->unk4;
    }
    return *this;
}

// FUNCTION: 0x00A09A90
FxName::~FxName()
{
    if (DAT_00C3FD28 && entry)
        ReleaseName(entry);
}

// FUNCTION: 0x00A09B50
void FUN_00A09B50()
{
    if (!DAT_00C3FD28) {
        DAT_00C3FD28 = static_cast<FxList<FxRefString*>*>(FxAlloc(sizeof(*DAT_00C3FD28)));
        if (DAT_00C3FD28)
            new (DAT_00C3FD28) FxList<FxRefString*>;
        FxName::NullName.FUN_00A09900("");
        FxAnimGroup::Default.FUN_00A09900("Default");
        FxActor::defaultActorName.FUN_00A09900("NewActor");
    }
}

template<> __declspec(noalias) FxList<FxRefString*>::Iterator FxList<FxRefString*>::Find(FxRefString* const&);

// Releases each distinct string once, clears duplicate references, and frees the name table.
// FUNCTION: 0x00A09BB0
void FUN_00A09BB0()
{
    DAT_00C3FD30.Clear();
    FxListNode<FxRefString*>* node = DAT_00C3FD28->Begin().node;
    FxListNode<FxRefString*>* end = DAT_00C3FD28->End().node;
    for (; node != end; node = node->next) {
        if (node->element) {
            FxRefString* key = node->element;
            key->~FxRefString();
            FxFree(node->element, sizeof(FxRefString));
            node->element = 0;
            FxListNode<FxRefString*>* found;
            while ((found = DAT_00C3FD28->Find(key).node) != end)
                found->element = 0;
        }
    }

    FxList<FxRefString*>* list = DAT_00C3FD28;
    FxListNode<FxRefString*>* head;
    if (DAT_00C3FD28 && (head = DAT_00C3FD28->head)) {
        node = head->next;
        if (node != head) {
            do {
                FxListNode<FxRefString*>* old = node;
                node = node->next;
                FxFree(old, sizeof(FxListNode<FxRefString*>));
            } while (node != list->head);
        }
        FxFree(list->head, sizeof(FxListNode<FxRefString*>));
        list->head = 0;
        list->count = 0;
    }
    FxFree(DAT_00C3FD28, sizeof(FxList<FxRefString*>));
    DAT_00C3FD28 = 0;
    FxName::NullName.entry = 0;
    FxAnimGroup::Default.entry = 0;
    FxActor::defaultActorName.entry = 0;
}

}
}
