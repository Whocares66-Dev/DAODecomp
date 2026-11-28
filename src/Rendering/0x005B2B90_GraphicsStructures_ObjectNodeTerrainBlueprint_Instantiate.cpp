// best attempt, score 4 (0 = match), Claude Opus (subscription): NAME:
// 0x005B2B30 GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain cannot be
// right because it is a __cdecl free function taking (memory, owner, blueprint)
// on the stack (3 pushes, caller add esp,0xc at 0x005B2BB6; its own matched
// file src/Rendering/0x005B2B30 is a placement-new wrapper), not a thiscall
// constructor; suggest a name like ObjectNodeTerrain::Create/Construct. Bytes:
// 0 differ, score 4 only from that name. What made it match: children as
// ECBase::ECDynArray<ObjectNodeBlueprint*> at +0xF8 (pad, first, last) with
// At(i) { if (i < size()) return (*this)[i]; return s_default; } over a checked
// operator[] (as in 0x005718A0), count = children.size() hoisted,
// node->materialInstance at +0x150 deleted via virtual dtor,
// AddRenderableNode(&node->member at +0x180).
namespace Graphics
{
class MaterialInstance
{
  public:
    virtual ~MaterialInstance();
};
class MaterialObjectManager
{
  public:
    static MaterialObjectManager *Get();
    void *CreateInstance(void *name);
    static int *GetDefaultMaterialName();
};
} // namespace Graphics

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    unsigned Size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T &operator[](unsigned n)
    {
        if (!(n < Size()))
            _invalid_parameter_noinfo();
        return first[n];
    }
    T &At(unsigned index)
    {
        if (index < Size())
        {
            return (*this)[index];
        }
        return s_default;
    }
    int alloc;
    T *first;
    T *last;
    T *end;
    static T s_default;
};
} // namespace ECBase

namespace GraphicsStructures
{
class ObjectNode;

class Object
{
  public:
    void AddRenderableNode(unsigned int nodeInterface);
};

class ObjectNode
{
  public:
    void AddChild(ObjectNode *child);
    int pad0[0x150 / 4];
    Graphics::MaterialInstance *materialInstance;
    int pad154[(0x180 - 0x154) / 4];
    int renderable;
};

class ObjectNodeTerrain
{
  public:
    static void *__cdecl Create(void *memory, void *owner, void *blueprint);
};

class ObjectNodeBlueprint
{
  public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void *Instantiate(void **cursor, void *a2, void *owner, void *a4, void *a5, void *a6);
    void InitNode(void *owner, void *a, void *node, void *b);
    int pad0[0x3D];
    ECBase::ECDynArray<ObjectNodeBlueprint *> children;
    int pad1[10];
};

class ObjectNodeTerrainBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual void *Instantiate(void **cursor, void *a2, void *owner, void *a4, void *a5, void *a6);

  private:
    int pad2[7];
    int name1[7];
};
} // namespace GraphicsStructures

// FUNCTION: 0x005B2B90
void *GraphicsStructures::ObjectNodeTerrainBlueprint::Instantiate(void **cursor, void *a2, void *owner, void *a4,
                                                                  void *a5, void *a6)
{
    ObjectNode *node = (ObjectNode *)ObjectNodeTerrain::Create(*cursor, owner, this);
    *cursor = (char *)*cursor + 0x470;
    InitNode(owner, a2, node, a6);
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
    {
        delete node->materialInstance;
    }
    node->materialInstance = (Graphics::MaterialInstance *)mgr->CreateInstance(&name1);
    if (node->materialInstance == 0)
    {
        node->materialInstance = (Graphics::MaterialInstance *)mgr->CreateInstance(
            Graphics::MaterialObjectManager::GetDefaultMaterialName());
    }
    unsigned count = children.Size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = (ObjectNode *)children.At(i)->Instantiate(cursor, a2, owner, a4, a5, a6);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    ((Object *)owner)->AddRenderableNode((unsigned int)&node->renderable);
    return node;
}
