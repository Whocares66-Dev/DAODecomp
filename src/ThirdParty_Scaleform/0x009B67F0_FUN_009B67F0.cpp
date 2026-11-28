namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    unsigned char type;
    void FUN_00983360();
} Value;
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
};
typedef struct
{
    char pad[0x34];
    GArrayDataBase<Value *> array;
    void FUN_009B67F0(int);
} Object;
// Resizes an array of values, releasing removed entries and clearing new
// entries.
// FUNCTION: 0x009B67F0
void Object::FUN_009B67F0(int n)
{
    if (n < 0)
        n = 0;
    unsigned old = array.size;
    for (unsigned i = n; i < old; ++i)
    {
        Value *p = array.data[i];
        if (p)
        {
            if (p->type >= 5)
                p->FUN_00983360();
            GMemory::Free(p);
        }
    }
    array.Resize(n);
    for (unsigned i = old; i < (unsigned)n; ++i)
        array.data[i] = 0;
}
