#include <intrin.h>

struct Entry { int next; unsigned hash; unsigned short value; };
struct Table { unsigned count, mask; Entry entries[1]; };
class HashTable {
public:
 Table* table;
 void FUN_009D8570(unsigned);
 void FUN_009D8080(const unsigned short*, unsigned);
};
// Inserts a two-byte value into a chained hash table.

// Hash-table lookup: walks the chain of entries starting at slot idx, comparing the
// entry's id with idx and its 16-bit tag with *key; returns the matching slot or -1.
struct GHashEntry {
    int next;      // next slot in the chain, -1 at the end, -2 for an empty slot
    int id;        // slot number this entry belongs to
    short tag;     // key tag
};

struct GHashBlock {
    int header[2];
    GHashEntry entries[1];   // the real count is not needed for the lookup
};

class GHashTable {
public:
    GHashBlock* block;    // +0x00
    int FUN_009D8190(short* key, int idx);
};

struct Buffer { int pad[3]; int* pages; };
struct DataView {
    int pad[5];
    Buffer* buffer;
    unsigned FUN_009D75A0(unsigned);
    unsigned FUN_009D81E0(unsigned);
};

struct PageArray { char pad[12]; unsigned char** pages; };
struct Data {
    char pad[20]; PageArray* data;
    unsigned FUN_009D75A0(unsigned);
    bool FUN_009D8230(unsigned, Data*, unsigned);
};
// Compares two ranges in paged byte arrays.

struct Pages { int pad[3]; unsigned char** pages; };
typedef struct {
    int pad0[4]; Pages* data; int pad14[29]; unsigned offset;
    void FUN_009D82D0(int a, int b, int c);
} ObjectData;
// Writes three 16-bit values into paged storage at the current offset.

struct GFxHashNode { void FUN_009D8080(const unsigned short* text, unsigned hash); void FUN_009D83A0(const unsigned short* text); };
// Hashes two bytes in reverse order and forwards the value with the input.

struct DAOHashTable { int unk0; unsigned mask; };
class DAOHashOwner {
public:
    DAOHashTable* table;
    int FUN_009D8190(const unsigned char* key, unsigned bucket);
    int FUN_009D83D0(const unsigned char* key);
};

class ChunkedByteBuffer {
public:
    unsigned int m_size;        // +0x00: element count; low 12 bits = index inside a chunk
    unsigned int m_chunkCount;  // +0x04
    unsigned int m_pad08;       // +0x08
    unsigned char** m_chunks;   // +0x0C: chunk table
    void FUN_009D79A0(unsigned int chunkIndex);
    void Push(const unsigned char* p);
};

struct Operations {
    void (__thiscall *addRef)(void*);
    void (__fastcall *release)(void*, int);
};
struct RefObject { int unk0; int unk4; Operations* unk8; };
struct Pair { int unk0; RefObject* unk4; };

// Copies a pair and updates the reference count of its second member.

// Converts two floats to int and forwards them, with a trailing 0, to the object at +0x14.

// Stand-in for the object at +0x14 (its class is not named in the packet).
class ScaleformCalleeStub {
public:
    void FUN_00946840(int a, int b, int c);
};

// Stand-in owner: only the member at +0x14 is used.
class ScaleformOwnerStub {
public:
    char pad0[0x14];
    ScaleformCalleeStub sub;
    void FUN_009DB780(float a, float b);
};

struct ScaleformObject {
    int pad0[5];
    void FUN_0094C290(int first, int second);
    int pad14[30];
    unsigned char unk8C;
    unsigned char unk8D;
    void FUN_009DB7B0(float first, float second);
};

// From src/ThirdParty_Scaleform/0x009D8080_FUN_009D8080.cpp
// FUNCTION: 0x009D8080
void HashTable::FUN_009D8080(const unsigned short* value, unsigned hash) {
 if (!table) FUN_009D8570(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_009D8570(table->mask * 2 + 2);
 Table* header = table; unsigned index = (volatile unsigned&)hash; index &= header->mask; _WriteBarrier();
 ++header->count;
 Table* t = table;
 Entry* entry = &t->entries[index];
 int next = entry->next;
 if (next == -2) { entry->next = -1; entry->value = *value; entry->hash = index; return; }
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
 Entry* freeEntry = &t->entries[freeIndex];
 if (entry->hash == index) {
  if (freeEntry) { freeEntry->next = next; freeEntry->hash = entry->hash; freeEntry->value = entry->value; }
  entry->value = *value; entry->next = freeIndex; entry->hash = index;
 } else {
  Entry* prev = &t->entries[entry->hash];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (freeEntry) { freeEntry->next = next; freeEntry->hash = entry->hash; freeEntry->value = entry->value; }
  prev->next = freeIndex; entry->value = *value; entry->next = -1; entry->hash = index;
 }
}

// From src/ThirdParty_Scaleform/0x009D8190_FUN_009D8190.cpp
// FUNCTION: 0x009D8190
int GHashTable::FUN_009D8190(short* key, int idx) {
    int cur = idx;
    GHashEntry* e = &block->entries[idx];
    if (e->next == -2 || e->id != idx) {
        return -1;
    }
    while (e->id != idx || e->tag != *key) {
        cur = e->next;
        if (cur == -1) {
            return -1;
        }
        e = &block->entries[cur];
    }
    return cur;
}

// From src/ThirdParty_Scaleform/0x009D81E0_FUN_009D81E0.cpp
// FUNCTION: 0x009D81E0
unsigned DataView::FUN_009D81E0(unsigned index) {
    unsigned result = 0;
    unsigned end = FUN_009D75A0(index);
    if (index < end) {
        do {
            result = (unsigned)*(unsigned char*)(buffer->pages[index >> 12] + (index & 0xfff)) ^ result * 0x21;
            ++index;
        } while (index < end);
    }
    return result;
}

// From src/ThirdParty_Scaleform/0x009D8230_FUN_009D8230.cpp
// FUNCTION: 0x009D8230
bool Data::FUN_009D8230(unsigned end, Data* other, unsigned otherStart) {
    unsigned start = end;
    end = FUN_009D75A0(start);
    unsigned otherEnd = other->FUN_009D75A0(otherStart);
    if (end - start != otherEnd - otherStart) return false;
    if (start < end) {
        unsigned char** a = data->pages; ((Data* volatile&)other) = (Data*)((Data* volatile&)other)->data->pages;
        do {
            if (a[start >> 12][start & 0xfff] != ((unsigned char**)(Data* volatile&)other)[otherStart >> 12][otherStart & 0xfff]) return false;
            ++start;
            ++otherStart;
        } while (start < end);
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x009D82D0_FUN_009D82D0.cpp
// FUNCTION: 0x009D82D0
void ObjectData::FUN_009D82D0(int a, int b, int c) {
    unsigned pos = offset + 4;
    data->pages[pos >> 12][pos & 0xfff] = (char)a;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(a >> 8);
    pos = offset + 6;
    data->pages[pos >> 12][pos & 0xfff] = (char)b;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(b >> 8);
    pos = offset + 8;
    data->pages[pos >> 12][pos & 0xfff] = (char)c;
    ++pos;
    data->pages[pos >> 12][pos & 0xfff] = (char)(c >> 8);
}

// From src/ThirdParty_Scaleform/0x009D83A0_FUN_009D83A0.cpp
// FUNCTION: 0x009D83A0
void GFxHashNode::FUN_009D83A0(const unsigned short* text) {
    unsigned i = 2;
    unsigned hash = 0x1505;
    do {
        hash = hash * 0x1003f + ((const unsigned char*)text)[--i];
    } while ((unsigned)i > 0);
    FUN_009D8080(text, hash);
}

// From src/ThirdParty_Scaleform/0x009D83D0_FUN_009D83D0.cpp
// FUNCTION: 0x009D83D0
int DAOHashOwner::FUN_009D83D0(const unsigned char* key)
{
    DAOHashTable* t = table;
    if (t == 0) return -1;
    unsigned i = 2;
    unsigned h = 0x1505;
    do {
        --i;
        h = h * 0x1003f + key[i];
    } while (i > 0);
    return FUN_009D8190(key, t->mask & h);
}

// From src/ThirdParty_Scaleform/0x009D8820_FUN_009D8820.cpp
// FUNCTION: 0x009D8820
void ChunkedByteBuffer::Push(const unsigned char* p)
{
    unsigned int idx = m_size >> 0xc;
    if (idx >= m_chunkCount) {
        FUN_009D79A0(idx);
    }
    m_chunks[idx][m_size & 0xfff] = *p;
    m_size = m_size + 1;
}

// From src/ThirdParty_Scaleform/0x009DB160_FUN_009DB160.cpp
// FUNCTION: 0x009DB160
Pair* __fastcall FUN_009DB160(Pair* self, void*, const Pair* other) {
    self->unk4 = 0;
    self->unk0 = other->unk0;
    RefObject* ref = other->unk4;
    if (ref) ref->unk8->addRef(ref);
    if (self->unk4) self->unk4->unk8->release(self->unk4, 0);
    self->unk4 = other->unk4;
    return self;
}

// From src/ThirdParty_Scaleform/0x009DB760_FUN_009DB760.cpp
// FUNCTION: 0x009DB760
void __fastcall FUN_009DB760(void* param)
{
    *(int*)((char*)param + 0x1c) = 0;
    *((char*)param + 0x8d) = 0;
}

// From src/ThirdParty_Scaleform/0x009DB780_FUN_009DB780.cpp
// FUNCTION: 0x009DB780
void ScaleformOwnerStub::FUN_009DB780(float a, float b)
{
    sub.FUN_00946840((int)a, (int)b, 0);
}

// From src/ThirdParty_Scaleform/0x009DB7B0_FUN_009DB7B0.cpp
// FUNCTION: 0x009DB7B0
void ScaleformObject::FUN_009DB7B0(float first, float second) {
    int secondInt = (int)second;
    int firstInt = (int)first;
    ScaleformObject* subobject = (ScaleformObject*)((char*)this + 0x14);
    subobject->FUN_0094C290(firstInt, secondInt);
    unk8D = 0;
}
