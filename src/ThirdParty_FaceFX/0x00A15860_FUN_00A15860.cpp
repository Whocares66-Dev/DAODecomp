namespace OC3Ent
{
namespace Face
{
class FxName;
class FxFaceGraphNode;
template <class T> class FxArray
{
  public:
    T *volatile data;
    volatile unsigned capacity, size;
    void FUN_00A0E430(T const &);
};
void __cdecl FxFree(void *, unsigned);
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
}
} // namespace OC3Ent
template <> void OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNode *>::FUN_00A0E430(FxFaceGraphNode *const &value)
{
    if (size >= capacity)
    {
        struct Storage
        {
            FxFaceGraphNode **data;
            unsigned capacity, size;
        } temp;
        if (capacity == 0)
            temp.capacity = 1;
        else
        {
            temp.capacity = capacity * 2;
            if (!temp.capacity)
            {
                temp.data = 0;
                goto copyElements;
            }
        }
        temp.data = (FxFaceGraphNode **)OC3Ent::Face::FxAlloc(temp.capacity * 4);
    copyElements:
        temp.size = 0;
        for (; temp.size < size; ++temp.size)
        {
            FxFaceGraphNode **dest = temp.data + temp.size;
            if (dest)
                *dest = data[temp.size];
        }
        FxFaceGraphNode **dest = temp.data + temp.size;
        if (dest)
            *dest = value;
        FxFaceGraphNode **old = data;
        data = temp.data;
        unsigned oldCapacity = capacity;
        (volatile unsigned &)capacity = temp.capacity;
        (volatile unsigned &)size = temp.size + 1;
        OC3Ent::Face::FxFree(old, oldCapacity * 4);
    }
    else
    {
        FxFaceGraphNode **p = data + size;
        if (p)
            *p = value;
        ++size;
    }
}

using namespace OC3Ent::Face;
void *__fastcall FUN_00A09010(FxName **);
class Table
{
  public:
    bool FUN_00A1A920(const char *, unsigned *);
};
class Outer
{
  public:
    void FUN_00A12EB0(FxFaceGraphNode *);
    int unk0, unk4;
    FxName *name;
    int unkC[6];
};
class OC3Ent::Face::FxFaceGraphNode
{
  public:
    int unk0[7];
    Outer *links;
    unsigned capacity, count;
    FxArray<FxFaceGraphNode *> outputs;
};
class FxGraph
{
  public:
    int unk0;
    FxFaceGraphNode **nodes;
    unsigned capacity, count;
    Table *table;
    void FUN_00A15860(unsigned clear);
};
// Clears node outputs and resolves input links through the name table.
// FUNCTION: 0x00A15860
void FxGraph::FUN_00A15860(unsigned clear)
{
    unsigned n = count;
    unsigned j = 0;
    if ((unsigned char)clear)
    {
        for (unsigned i = 0; i < n; ++i)
        {
            FxFaceGraphNode *node = nodes[i];
            if (node)
            {
                void *p = node->outputs.data;
                node->outputs.data = 0;
                unsigned size = node->outputs.capacity;
                node->outputs.capacity = 0;
                node->outputs.size = 0;
                FxFree(p, size * 4);
            }
        }
    }
    for (unsigned i = 0; i < n; ++i)
    {
        FxFaceGraphNode *node = nodes[i];
        if (node)
        {
            for (unsigned end = node->count; j < end; ++j)
            {
                Outer *link = node->links + j;
                FxFaceGraphNode *found = 0;
                clear = 0;
                if (table)
                {
                    table->FUN_00A1A920((const char *)FUN_00A09010(&link->name), &clear);
                    found = (FxFaceGraphNode *)clear;
                }
                node->links[j].FUN_00A12EB0(found);
                if (found)
                    found->outputs.FUN_00A0E430(node);
            }
        }
        j = 0;
    }
}
