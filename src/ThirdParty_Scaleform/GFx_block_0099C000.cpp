#include <string.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

__forceinline void *operator new(unsigned, void *p)
{
    return p;
}

struct SharedData
{
    int unk0, unk4, unk8, refs;
    unsigned hash;
};

struct Payload
{
    unsigned char unk0, unk1;
    unsigned short unk2;
    unsigned unk4, unk8, unkC;

    void FUN_00982A50(const Payload &);

    __forceinline Payload(const Payload &other)
    {
        FUN_00982A50(other);
        unk1 = other.unk1;
    }
};

struct Ptr
{
    SharedData *p;

    __forceinline Ptr(const Ptr &other) : p(other.p)
    {
        ++p->refs;
        _ReadWriteBarrier();
    }
};

struct Value
{
    Ptr ref;
    Payload payload;

    Value &operator=(const Value &);
    __forceinline Value(const Value &other) : ref(other.ref), payload(other.payload)
    {
    }
};

struct Obj
{
    unsigned next;
    Value value;

    Obj(const Obj &);
    __forceinline Obj(const Value &v) : next(-1), value(v)
    {
    }
};

struct Table
{
    unsigned count, mask;
    Obj entries[1];
};

struct Hash
{
    Table *table;

    void FUN_0099BD00(unsigned);
    void FUN_0099C120(const Value &, volatile unsigned);
};

// Inserts a value into its hash bucket and repairs the chain if an entry is
// displaced.

struct HNode
{
    int pad[4];
    unsigned hash;
};
struct Output
{
    void FUN_00983480(const unsigned char *data);
};
struct HashSet
{
    void *table;
    unsigned FindIndex(HNode *const *key, unsigned index);
    bool FUN_0099C240(HNode *const *key, Output *out);
};
struct EntryRecord
{
    int pad0;
    unsigned char data[20];
};
// Looks up a hashed entry and optionally copies its value to the output.

// Hash-set lookup: computes the key's hash on demand, finds its entry and
// returns the address of the entry's value, or 0.

struct HashKeyObj
{
    int pad0[2];
    int flag8; // +0x08: hash not yet computed when 0
    int pad1;
    unsigned hash;       // +0x10
    void FUN_009808A0(); // computes the hash (called with this = the key)
};

struct HashSetEntry
{
    int pad0;
    void *value; // +0x04
    int pad1[7]; // entries are 36 bytes
};

struct HashSetBlock
{
    int pad0;
    __forceinline unsigned MaskHash(HashKeyObj **key)
    {
        return (*key)->hash & mask;
    }
    unsigned mask; // +0x04
    int pad1;
};

struct HashSetT
{
    HashSetBlock *table; // +0x00
    int FUN_0099BAE0(void *const &key, unsigned hash);
    void *FUN_0099C900(HashKeyObj **key);
};

struct Node
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual char *f14();
    char pad[0x18];
    unsigned unk1C;
};
struct Container
{
    char pad[0xc];
    Node *unkC;
};
struct Text
{
    unsigned flags;
    int pad[2];
    char text[1];
};
struct Data
{
    char pad[8];
    unsigned unk8;
    Text *unkC;
    char pad10[4];
    Container *unk14;
};
struct Arg
{
    char *text;
    unsigned flags;
};
int __stdcall FUN_0090F000(char *, char *);
struct Wrapper
{
    Data *data;
    int FUN_0099DF80(Arg *);
};
// Compares the requested flags and text with the wrapped data.

struct ScaleformObject
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual const unsigned char *f38();
    int pad04[6];
    unsigned unk1C;
};
struct ScaleformOwner
{
    int pad0[3];
    ScaleformObject *unk0C;
};
struct ScaleformString
{
    unsigned flags;
    int pad04[2];
    unsigned char text[1];
};
struct ScaleformKey
{
    int pad0[2];
    unsigned unk08;
    ScaleformString *unk0C;
    int unk10;
    ScaleformOwner *unk14;
};
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
// Hashes the key text and combines its flags with the owner's flags.

struct HashItem
{
    const char *text;
    unsigned flags;
};
class HashTable
{
  public:
    struct Data
    {
        unsigned unk0;
        unsigned mask;
    };
    Data *table;
    int FUN_0099EAD0(HashItem *item, unsigned value);
    int FUN_0099EB30(HashItem *item);
};
unsigned __stdcall FUN_0090F100(const unsigned char *text, unsigned length, unsigned initial);
// Looks up a string item using a seeded hash and masked hash value.

__forceinline unsigned Scan(int *p)
{
    unsigned limit = p[1], n = 0;
    int *q = p + 2;
    do
    {
        if (*q != -2)
            break;
        ++n;
        q += 3;
    } while (n <= limit);
    return n;
}
struct FUN_0099EE00
{
    int *items;
    int *Function(int *out);
};
// Finds the first occupied 12-byte entry and returns its owner and index.

struct Temp
{
    unsigned unk0;
    unsigned FUN_0099E000(unsigned value);
};
struct Owner
{
    void FUN_0099F3F0(unsigned *param, unsigned value);
    void FUN_0099F4F0(unsigned *param);
};

// From src/ThirdParty_Scaleform/0x0099E950_FUN_0099E950.cpp
// FUNCTION: 0x0099E950
int *__fastcall FUN_0099E950(int *param)
{
    int **value = (int **)((char *)param + 0x20);
    ++**value;
    return *value;
}
