class SourceBuffer;
class DestinationBuffer;
struct RefHolder;
struct RefVtable
{
    void(__thiscall *AddRef)(RefHolder *);
};
struct RefHolder
{
    char pad[8];
    RefVtable *vtable;
};
class List
{
  public:
    int a, b, c;
    void FUN_00988640(const List *);
    __forceinline void init(const List *src)
    {
        a = 0;
        b = 0;
        c = 0;
        FUN_00988640(src);
    }
};
class DestinationBuffer
{
  public:
    char pad[12];
    DestinationBuffer *Copy(const SourceBuffer *, int);
    RefHolder *ref;
    List list;
    int unk1C;
    int unk20;
    short unk24;
    DestinationBuffer *FUN_0098B550(const DestinationBuffer *, int *);
};
// Copies the buffer and associated state, assigning a new sequence number.
// FUNCTION: 0x0098B550
DestinationBuffer *DestinationBuffer::FUN_0098B550(const DestinationBuffer *src, int *counter)
{
    Copy((const SourceBuffer *)src, (int)counter);
    RefHolder *r = src->ref;
    if (r)
        r->vtable->AddRef(r);
    ref = src->ref;
    list.init(&src->list);
    unk1C = src->unk1C;
    unk24 = 0;
    int n = counter[6];
    counter[6] = n + 1;
    unk20 = n;
    return this;
}
