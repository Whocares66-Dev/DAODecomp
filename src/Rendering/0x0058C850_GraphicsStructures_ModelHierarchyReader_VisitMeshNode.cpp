void __cdecl _invalid_parameter_noinfo();
namespace Stub
{
class Dword
{
  public:
    void *GetDword_0x0();
};
} // namespace Stub

class MeshIface
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual int *vf8(void *arg);
};

struct NodeEntry
{
    Stub::Dword first;
    int second;
};

extern NodeEntry DAT_00c31c1c;

struct NodeVec
{
    int pad;
    NodeEntry *first;
    NodeEntry *last;
    NodeEntry *end;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    NodeEntry &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

struct NodeTable
{
    NodeVec v;
    unsigned Count() const
    {
        return v.size();
    }
    NodeEntry &Get(unsigned i)
    {
        if (i < v.size())
        {
            return v[i];
        }
        return DAT_00c31c1c;
    }
};

struct NodeRegistry
{
    char pad[0x34];
    NodeTable t;
    unsigned Count() const
    {
        return t.Count();
    }
    NodeEntry &Get(unsigned i)
    {
        return t.Get(i);
    }
};

struct MeshNode
{
    char pad0[0xdc];
    int unkDC;
    char padE0[0xf0 - 0xe0];
    unsigned unkF0;
    char padF4[0x14c - 0xf4];
    int *unk14C;
    int unk150;
    unsigned index;
};

namespace GraphicsStructures
{
class ModelHierarchyReader
{
  public:
    char pad0[0x24];
    Stub::Dword sync;
    NodeRegistry *Registry()
    {
        return (NodeRegistry *)sync.GetDword_0x0();
    }
    bool VisitNodeChildren(void *node);
    bool VisitMeshNode(void *meshNode);
};
} // namespace GraphicsStructures

// FUNCTION: 0x0058C850
bool GraphicsStructures::ModelHierarchyReader::VisitMeshNode(void *meshNode)
{
    MeshNode *node = (MeshNode *)meshNode;
    VisitNodeChildren(node);
    if (node->unkF0 > 0)
    {
        unsigned count = Registry()->Count();
        unsigned idx = node->index;
        if (!(count > idx && *(void **)&Registry()->Get(idx).first != 0))
        {
            return false;
        }
    }
    if (node->unkF0 > 0)
    {
        unsigned idx = node->index;
        MeshIface *o = (MeshIface *)Registry()->Get(idx).first.GetDword_0x0();
        int *res = o->vf8(&node->unkDC);
        node->unk14C = res;
        if (res == 0)
        {
            return false;
        }
        node->unk150 = res[0x4c / 4];
    }
    return true;
}
