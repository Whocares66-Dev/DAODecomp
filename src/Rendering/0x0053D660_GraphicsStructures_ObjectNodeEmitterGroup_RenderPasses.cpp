#include "Graphics/MaterialTechnique.h" // verified class header (tools/adopt.py)
// Isolate the secondary header's overlapping string and footprint declarations.
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
class ObjectNodeEmitter;
}
namespace std
{
// This element specialization supplies the default element used by checked
// access. Keep the allocator and pointer layout of the verified primary
// template.
template <> struct vector<GraphicsStructures::ObjectNodeEmitter *>
{
    int alval;
    GraphicsStructures::ObjectNodeEmitter **first;
    GraphicsStructures::ObjectNodeEmitter **last;
    GraphicsStructures::ObjectNodeEmitter **end;
    static GraphicsStructures::ObjectNodeEmitter *s_default;
    vector(unsigned n = 0);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    __declspec(noinline) void push_back(GraphicsStructures::ObjectNodeEmitter *const &v)
    {
        if (last != end)
            *last++ = v;
    }
};
} // namespace std

template <class T> __forceinline unsigned VectorSize(const std::vector<T> &v)
{
    return v.first == 0 ? 0 : (unsigned)(v.last - v.first);
}
template <class T> struct VectorIterator
{
    const std::vector<T> *owner;
    T *ptr;
    __forceinline VectorIterator(T *p, const std::vector<T> *c) : owner(c), ptr(p)
    {
    }
    __forceinline VectorIterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline VectorIterator operator+(int n) const
    {
        VectorIterator tmp = *this;
        return tmp += n;
    }
    __forceinline T &operator*() const
    {
        return *ptr;
    }
};
template <class T> __forceinline T &VectorIndex(std::vector<T> &v, unsigned i)
{
    if (!(i < VectorSize(v)))
        _invalid_parameter_noinfo();
    return *(VectorIterator<T>(v.first, &v) + i);
}
template <class T> __forceinline T &VectorAt(std::vector<T> &v, unsigned i)
{
    if (i < VectorSize(v))
        return VectorIndex(v, i);
    return std::vector<T>::s_default;
}
template <class T> __forceinline T &VectorAtOrDefault(std::vector<T> &v, unsigned i)
{
    if (i < VectorSize(v))
    {
        if (!(i < VectorSize(v)))
            _invalid_parameter_noinfo();
        return v.first[i];
    }
    return std::vector<T>::s_default;
}

namespace SmartData
{
class Attribute
{
  public:
    void *Get();
};
} // namespace SmartData

namespace Graphics
{
class IBaseObject : public IMemoryFootprint
{
  public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned GetFlags();
};

class IRenderableNode
{
  public:
    virtual int GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void *context);
    virtual SmartData::Attribute *GetMaterialInstance();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual IBaseObject *GetOwnerObject();
    virtual void vf3C();
    virtual void vf40();
    virtual void RenderPasses(void *a, MaterialPass *pass, void *c);
};
} // namespace Graphics

namespace GraphicsStructures
{
class ObjectNodeEmitter;

class ObjectNodeEmitterGroup
{
  public:
    void RenderPasses(void *a, void *pass, void *c);
    char pad0[0xc0];
    std::vector<ObjectNodeEmitter *> emitterList;
};
} // namespace GraphicsStructures

// FUNCTION: 0x0053D660
void GraphicsStructures::ObjectNodeEmitterGroup::RenderPasses(void *a, void *pass, void *c)
{
    unsigned count;
    if (emitterList.first == 0)
        *(volatile unsigned *)&count = 0;
    else
        *(volatile unsigned *)&count = emitterList.last - emitterList.first;
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeEmitter *e = VectorAt(emitterList, i);
        SmartData::Attribute *attr = ((Graphics::IRenderableNode *)((char *)e + 0x180))->GetMaterialInstance();
        if (attr != 0)
        {
            Graphics::MaterialTechnique *t =
                (Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)((SmartData::Attribute *)attr)->Get())
                    ->GetTechnique();
            Graphics::MaterialPass *r = (Graphics::MaterialPass *)t->GetPass((unsigned)c);
            if (r != 0)
            {
                e = VectorAtOrDefault(emitterList, i);
                Graphics::IBaseObject *m = ((Graphics::IRenderableNode *)((char *)e + 0x180))->GetOwnerObject();
                unsigned flags = m->GetFlags();
                if ((flags & 0x20) != 0)
                {
                    e = VectorAtOrDefault(emitterList, i);
                    ((Graphics::IRenderableNode *)((char *)e + 0x180))->RenderPasses(a, r, c);
                }
            }
        }
    }
}
