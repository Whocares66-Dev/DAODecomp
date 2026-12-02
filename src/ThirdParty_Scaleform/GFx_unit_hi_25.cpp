#include <intrin.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct EntryData
{
    int refs;
    char active;
};
struct Entry
{
    EntryData *data;
    int value;
};
struct Array
{
    Entry *entries;
    int size;
    void FUN_00924580(int);
};
struct State
{
    char pad[0x67c];
    Array array;
};

struct Value
{
    unsigned char type;
    int data[3];
    double FUN_00983A20(void *);
    void FUN_00983360();
};
struct Object
{
    char pad[0x78];
    char *unk78;
};
struct Interface;
struct VTable
{
    void *slots[13];
    void(__thiscall *get)(Interface *, char **, char *, Value *);
};
struct Interface
{
    VTable *vtable;
};
struct Context
{
    char pad[0x10];
    Interface iface;
};
