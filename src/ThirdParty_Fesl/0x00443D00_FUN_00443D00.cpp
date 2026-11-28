namespace Fesl
{
struct Allocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned char *Alloc(unsigned, int);
    virtual void Free(void *, int);
    static Allocator *GetInstance();
};
} // namespace Fesl
struct Src
{
    int pad[9];
    int unk24;
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void Init();
};
struct FUN_004244C0_Class
{
    void Init();
};
typedef __int64 Pair;
struct Entry
{
    int key, unk;
    Pair pair;
};
struct Sink
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void *, Entry *, unsigned, int, int);
    virtual void v10(void *, Pair *, unsigned, int, int, int, int);
};
struct Top
{
    virtual void v0();
    virtual Sink *v1();
};
Top *FUN_0041E250();
struct Fesl_Holder
{
    void FUN_00443B80(Src *, const int *);
    void FUN_00443D00(Pair *, unsigned, int *, const int *);
};
// Submits a list of pairs, optionally with keys, using temporary allocated
// storage.
// FUNCTION: 0x00443D00
void Fesl_Holder::FUN_00443D00(Pair *pairs, unsigned count, int *keys, const int *values)
{
    FeslFields fields;
    if (!keys)
    {
        unsigned size = (count + 8) * 32;
        unsigned char *buffer = Fesl::Allocator::GetInstance()->Alloc(size, 2);
        fields.FUN_00424460(buffer, size);
        FUN_0041E250()->v1()->v10(&fields, pairs, count, 0, 0, 0, 0);
        FUN_00443B80((Src *)&fields, values);
        Fesl::Allocator::GetInstance()->Free(buffer, 2);
    }
    else
    {
        unsigned size = (count + 9) * 32;
        unsigned char *buffer = Fesl::Allocator::GetInstance()->Alloc(size, 2);
        fields.FUN_00424460(buffer, size);
        Entry *entries = (Entry *)Fesl::Allocator::GetInstance()->Alloc(count * 16, 2);
        unsigned i = 0;
        if (i < count)
        {
            Entry *entry = entries;
            do
            {
                entry->key = keys[i];
                entry->pair = pairs[i];
                ++i;
                ++entry;
            } while (i < count);
        }
        FUN_0041E250()->v1()->v9(&fields, entries, count, 0, 0);
        FUN_00443B80((Src *)&fields, values);
        Fesl::Allocator::GetInstance()->Free(entries, 2);
        Fesl::Allocator::GetInstance()->Free(buffer, 2);
    }
    ((FUN_004244C0_Class *)&fields)->Init();
}
