extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector;
template <class T> class _Vector_iterator
{
  public:
    const vector<T> *container;
    T *ptr;
    __forceinline _Vector_iterator(T *p, const vector<T> *v) : ptr(p), container(v)
    {
    }
    __forceinline _Vector_iterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline _Vector_iterator operator+(int n) const
    {
        _Vector_iterator t = *this;
        return t += n;
    }
    __forceinline T &operator*() const
    {
        return *ptr;
    }
};
template <class T> class vector
{
  public:
    __forceinline unsigned int Count() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (!(i < Count()))
            _invalid_parameter_noinfo();
        return *(begin() + i);
    }
    __forceinline _Vector_iterator<T> begin()
    {
        return _Vector_iterator<T>(first, this);
    }
    int unk0;
    T *first;
    T *last;
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    __forceinline T &operator[](unsigned int i)
    {
        if (i < this->Count())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
} // namespace ECBase

namespace GraphicsStructures
{
class ObjectNodeBlueprint
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual bool vf30();
    virtual bool vf34();
    virtual bool vf38();
    virtual bool vf3c();
    virtual bool vf40();
    virtual bool vf44();
    virtual bool vf48();
    virtual bool vf4c();
    virtual bool vf50();
    virtual bool vf54();
    virtual bool vf58();
    virtual bool vf5c();
    virtual bool vf60();
    virtual bool vf64();
    virtual void *vf68();
    virtual void *vf6c();
    virtual void *vf70();
    virtual void *vf74();
    virtual void *vf78();
    virtual void *vf7c();
    virtual void *vf80();
    virtual void *vf84();
    virtual void *vf88();
    virtual void *vf8c();
    virtual void *vf90();
    virtual void *vf94();
    virtual void *vf98();
    virtual void *vf9c();
    virtual void *vfa0();
    char pad0[0xf4];
    ECBase::ECDynArray<ObjectNodeBlueprint *> children;
};

class ModelHierarchyReader
{
  public:
    bool VisitNodeChildren(ObjectNodeBlueprint *volatile node);
    bool VisitChildNode(void *node);
    bool VisitMeshNode(void *meshNode);
    bool VisitLightProbeNode(void *probeNode);
    bool VisitChildNodeAndFinish(void *node);
};
} // namespace GraphicsStructures

// FUNCTION: 0x0058CBD0
bool GraphicsStructures::ModelHierarchyReader::VisitNodeChildren(ObjectNodeBlueprint *volatile node)
{
    int i = 0;
    ObjectNodeBlueprint *self = node;
    if (!self->children.first)
        node = 0;
    else
        node = (ObjectNodeBlueprint *)(self->children.last - self->children.first);
    if ((unsigned)(ObjectNodeBlueprint *&)node > i)
    {
        do
        {
            ObjectNodeBlueprint *child = self->children[i];
            if (child->vf30())
            {
                VisitMeshNode(child->vf6c());
            }
            else if (child->vf34())
            {
                VisitNodeChildren(child);
            }
            else if (child->vf38())
            {
                VisitChildNode(child->vf74());
            }
            else if (child->vf3c())
            {
                VisitChildNode(child->vf78());
            }
            else if (child->vf40())
            {
                VisitLightProbeNode(child->vf7c());
            }
            else if (child->vf44())
            {
                VisitChildNodeAndFinish(child->vf80());
            }
            else if (child->vf64())
            {
                VisitChildNode(child->vfa0());
            }
            else if (child->vf48())
            {
                VisitChildNode(child->vf84());
            }
            else if (child->vf4c())
            {
                VisitChildNode(child->vf88());
            }
            else if (child->vf50())
            {
                VisitChildNode(child->vf8c());
            }
            else if (child->vf54())
            {
                VisitChildNode(child->vf90());
            }
            else if (child->vf58())
            {
                VisitChildNode(child->vf94());
            }
            else if (child->vf5c())
            {
                VisitChildNode(child->vf98());
            }
            else if (child->vf60())
            {
                VisitNodeChildren(child);
            }
            ++i;
        } while ((unsigned)i < (unsigned)(ObjectNodeBlueprint *&)node);
    }
    return true;
}
