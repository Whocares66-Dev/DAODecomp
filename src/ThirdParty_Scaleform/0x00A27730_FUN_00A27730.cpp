namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size;
    unsigned capacity;
    GArrayDataBase() : data(0), size(0), capacity(0)
    {
    }
    void *operator new(unsigned int n)
    {
        return GMemory::Alloc(n);
    }
    void Resize(unsigned);
};
class GTextureImplNode
{
  public:
    char pad[0x14];
    bool unk14;
    char pad15[3];
    GArrayDataBase<void *> *unk18;
    void FUN_00A27730(void *);
};
// Adds a pointer to the node's stored collection.
// FUNCTION: 0x00A27730
void GTextureImplNode::FUN_00A27730(void *value)
{
    if (unk18)
    {
        if (!unk14)
        {
            GArrayDataBase<void *> *a = new GArrayDataBase<void *>;
            unk18 = a;
            if (!a)
                return;
            unsigned n = a->size + 1;
            a->Resize(n);
            a->data[n - 1] = value;
            unk14 = true;
        }
        GArrayDataBase<void *> *a = unk18;
        unsigned n = a->size + 1;
        a->Resize(n);
        a->data[n - 1] = value;
    }
    else
        unk18 = (GArrayDataBase<void *> *)value;
}
