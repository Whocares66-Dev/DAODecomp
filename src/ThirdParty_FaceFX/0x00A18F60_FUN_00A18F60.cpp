namespace OC3Ent
{
namespace Face
{

struct FxClass
{
    bool FUN_00A0DBA0(FxClass *);
};

struct FxName
{
    int *p;
    static int *NullName;

    bool equals(const FxName &other)
    {
        if (p)
            return *p == *other.p;
        p = NullName;
        return *p == *other.p;
    }
};

struct Vec
{
    float x, y, z;
    Vec(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    Vec(const Vec &other) : x(other.x), y(other.y), z(other.z)
    {
    }

    Vec operator-(const Vec &other) const
    {
        return Vec(x - other.x, y - other.y, z - other.z);
    }
};

struct FxNamedObject
{
    virtual ~FxNamedObject();
    FxName name;

    bool NameEquals(const FxName &other)
    {
        if (name.p)
            return *name.p == *other.p;
        name.p = FxName::NullName;
        return *static_cast<int *volatile &>(name.p) == *other.p;
    }
};

struct FxBone : FxNamedObject
{
    Vec pos;
    float rot[4];
    Vec scale;
    FxBone(FxName &, const Vec &, float *, const Vec &);
    ~FxBone();
};

struct FxEntry
{
    int id;
    FxBone bone;
    FxEntry(int id, FxName &name, const Vec &pos, float *rot, const Vec &scale) : id(id), bone(name, pos, rot, scale)
    {
    }
};

struct FxBonePoseNode
{
    virtual FxClass *GetClassDesc();
    FxName name;
    int pad8[15];
    FxBone *bones;
    unsigned capacity, count;
};

} // namespace Face
} // namespace OC3Ent

using namespace OC3Ent::Face;

template <class T> __forceinline void Swap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <class T> struct FxArray
{
    T *data;
    unsigned capacity, size;
    ~FxArray();
    void FUN_00A187F0(unsigned);
    void FUN_00A18930(const T &);

    __forceinline T *End()
    {
        return size + data;
    }
};

extern FxClass *DAT_00C4BDB8, *DAT_00C4BDB0;
FxClass *FUN_00A150F0();
FxClass *FUN_00A13DB0();

struct FUN_00A15690Owner
{
    int unk0;
    FxArray<FxBonePoseNode *> nodes;
    int unk10;
    struct Range
    {
        FxClass *key;
        FxArray<FxBonePoseNode *> nodes;
    } *ranges;
    int FUN_00A15690(FxClass *);
};

struct FaceFXObject
{
    int FUN_00A1AB50(FxName *);
};

struct FUN_00A18F60Owner : FxBone
{
    int pad30[7];
    FxArray<FxEntry> entries;
    void FUN_00A18F60(FUN_00A15690Owner *, FaceFXObject *);
};

static __forceinline FxClass *BonePoseClass()
{
    if (!DAT_00C4BDB8)
        DAT_00C4BDB8 = FUN_00A150F0();
    return DAT_00C4BDB8;
}

static __forceinline FxClass *GraphNodeClass()
{
    if (!DAT_00C4BDB0)
        DAT_00C4BDB0 = FUN_00A13DB0();
    return DAT_00C4BDB0;
}

struct Iterator
{
    FxBonePoseNode **p;
    Iterator(FxBonePoseNode **ptr) : p(ptr)
    {
    }
    Iterator(const Iterator &other) : p(other.p)
    {
    }
    operator FxBonePoseNode **() const
    {
        return p;
    }
    Iterator &operator++()
    {
        ++p;
        return *this;
    }
    FxBonePoseNode *operator*() const
    {
        return *p;
    }
};

static __forceinline Iterator begin(FUN_00A15690Owner *graph)
{
    FxClass *type = BonePoseClass();
    if (type != GraphNodeClass())
    {
        int index = graph->FUN_00A15690(type);
        if (index != -1)
            return graph->ranges[index].nodes.data;
        return graph->nodes.data + graph->nodes.size;
    }
    return graph->nodes.data;
}

static __forceinline Iterator end(FUN_00A15690Owner *graph)
{
    FxClass *type = BonePoseClass();
    if (type != GraphNodeClass())
    {
        int index = graph->FUN_00A15690(type);
        if (index != -1)
            return graph->ranges[index].nodes.End();
        return graph->nodes.data + graph->nodes.size;
    }
    return graph->nodes.data + graph->nodes.size;
}

// Rebuilds the entries for this bone from graph poses, storing position and
// scale deltas.
// FUNCTION: 0x00A18F60
void FUN_00A18F60Owner::FUN_00A18F60(FUN_00A15690Owner *graph, FaceFXObject *object)
{
    {
        FxArray<FxEntry> old;
        old.data = 0;
        old.capacity = 0;
        old.size = 0;
        Swap(old.data, entries.data);
        Swap(old.capacity, entries.capacity);
        Swap(old.size, entries.size);
    }

    unsigned count = 0;
    Iterator p = begin(graph);
    Iterator last = end(graph);
    for (; p != last; ++p)
    {
        FxBonePoseNode *node = *p;
        if (node)
        {
            FxClass *type = BonePoseClass();
            FxClass *actual = node->GetClassDesc();
            if (!actual || !actual->FUN_00A0DBA0(type))
                node = 0;
        }
        else
        {
            node = 0;
        }

        for (unsigned i = 0, num = node->count; i < num; ++i)
        {
            if (node->bones[i].NameEquals(name))
                ++count;
        }
    }

    entries.FUN_00A187F0(count);
    for (p = begin(graph); p != last; ++p)
    {
        FxBonePoseNode *node = *p;
        for (unsigned i = 0, num = node->count; i < num; ++i)
        {
            FxBone &bone = node->bones[i];
            if (bone.name.equals(name))
            {
                FxEntry entry(object->FUN_00A1AB50(&node->name), bone.name, bone.pos - pos, bone.rot,
                              bone.scale - scale);
                entries.FUN_00A18930(entry);
            }
        }
    }
}
