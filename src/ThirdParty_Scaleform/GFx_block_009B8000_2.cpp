#include <windows.h>
#include <string.h>

class GASBooleanObject
{
  public:
    char pad0[0x30];
    unsigned char unk30;
    void vfunction3(unsigned char *__restrict out);
};
// Copies the Boolean value into an output value.

template <class T, class E> class GASPrototype
{
  public:
    GASPrototype(int *, int, int);
    int pad[3];
};
class GASColorObject
{
  public:
    int pad[4];
};
class GASEnvironment;
extern int DAT_00B520AC;
class GASColorProto : public GASPrototype<GASColorObject, GASEnvironment>
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASColorProto(int *, int, int);
    void FUN_009AC430(int *, int *, int);
};

struct Ref;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefTarget *unk8;
};
struct Source;
struct Input
{
    int pad0[30];
    Source *unk78;
};
struct Source
{
    void FUN_00939640(Ref **, int);
};
struct Receiver
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(Source **, Ref *);
};
void FUN_009A4920(int, int);
struct Object
{
    int pad0[4];
    Receiver unk10;
    void FUN_009BAD80(Input *);
};
// Calls a receiver using a value obtained from the input, then releases it.

struct RefCountedData
{
    int unk0;
    int unk4;
    volatile LONG refs;
};
struct FUN_009BB110_Context
{
    int unk0;
    RefCountedData *unk4;
    int unk8;
    int unkC;
    FUN_009BB110_Context *FUN_009BB110(const FUN_009BB110_Context *other);
};
// Copies four fields and increments the shared object's reference count.

unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
struct StringData
{
    unsigned length;
    unsigned unk4, unk8;
    unsigned char text[1];
};
struct Entry
{
    unsigned next;
    StringData *key;
    unsigned unk8, unkC;
};
struct Table
{
    unsigned unk0, mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    unsigned FUN_009BB150(StringData **key, unsigned index);
};
// Searches a hash chain for a matching string.

struct HashData
{
    unsigned length;
    unsigned pad[2];
    unsigned char text[1];
};
struct HashInput
{
    HashData *data;
};
struct Progress
{
    unsigned loaded, total;
};
struct Pair
{
    const HashInput *input;
    const Progress *value;
    __forceinline Pair(const HashInput &key, const Progress &progress) : input(&key), value(&progress)
    {
    }
};
struct FUN_009BBC70_Class
{
    void FUN_009BBA90(const Pair &input, unsigned hash);
    void FUN_009BBC70(const HashInput &key, const Progress &progress);
};
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
struct HashArgs
{
    unsigned length;
    const unsigned char *text;
};
__forceinline unsigned HashText(HashArgs args)
{
    return FUN_0090F100(args.text, args.length, 0x1505);
}
// Computes a case-insensitive hash and inserts a string/progress pair.

// From src/ThirdParty_Scaleform/0x009BAD80_FUN_009BAD80.cpp
// FUNCTION: 0x009BAD80
void Object::FUN_009BAD80(Input *input)
{
    Ref *ref;
    input->unk78->FUN_00939640(&ref, 0x1d);
    unk10.vf3C(&input->unk78, ref);
    if (ref)
        ref->unk8->unk4(ref, 0);
    FUN_009A4920((int)&input->unk78, (int)&unk10);
}
