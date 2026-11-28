#include <stddef.h>
inline void *operator new(size_t, void *p)
{
    return p;
}
struct Range
{
    const char *first;
    const char *last;
    int unk8;
    int unkC;
};
struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    int alloc;
    void FUN_00433270(const char *, const char *);
};
struct Record
{
    int data[25];
};
struct FeslDerived
{
    int data[21];
    FeslDerived();
    void FUN_0043CE70();
};
struct Stream
{
    int data[21];
    Stream *FUN_00440760(const FeslDerived &);
    void FUN_0043CE70();
};
namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const void *);
};
} // namespace Physics
struct FeslAllocator
{
    void FUN_0041CEC0(void *, int);
};
Record *__cdecl FUN_00438970(Record *, Record *, Range *, unsigned char);
bool __cdecl FUN_00438210(const Range *, const Range *);
namespace std
{
template <class T> struct vector
{
    T *first;
    T *last;
    T *end;
    int unkC;
    unsigned char unk10;
    T *FUN_00441130(T *, const char **);
    void *FUN_00441250(Range *);
};
} // namespace std
struct Locals
{
    FeslBuffer buffer;
    int stream[21];
    int value[21];
};
// Finds or inserts a record for a range and returns its value.
// FUNCTION: 0x00441250
template <class T> void *std::vector<T>::FUN_00441250(Range *key)
{
    T *last0 = last;
    T *pos = FUN_00438970(first, last0, key, unk10);
    if (pos == last0 || FUN_00438210(key, (Range *)pos))
    {
        Locals local;
        FeslDerived *value = new (local.value) FeslDerived;
        local.buffer.begin = 0;
        local.buffer.current = 0;
        local.buffer.end = 0;
        ((Physics::MemoryReadStream *)&local.buffer.alloc)->vfunction8(&key->unkC);
        local.buffer.FUN_00433270(key->first, key->last);
        Stream *stream = (Stream *)local.stream;
        stream->FUN_00440760(*value);
        T *result = FUN_00441130(pos, (const char **)&local.buffer);
        stream->FUN_0043CE70();
        int size = local.buffer.end - local.buffer.begin;
        if (size > 1 && local.buffer.begin)
            ((FeslAllocator *)&local.buffer.alloc)->FUN_0041CEC0(local.buffer.begin, size);
        ((FeslDerived *)local.value)->FUN_0043CE70();
        pos = result;
    }
    return (char *)pos + 16;
}
template void *std::vector<Record>::FUN_00441250(Range *);
