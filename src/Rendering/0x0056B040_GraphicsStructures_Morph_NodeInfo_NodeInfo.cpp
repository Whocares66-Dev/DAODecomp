#include "Graphics/IMemoryFootprint.h"
namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};
template <class T> struct allocator
{
    allocator()
    {
    }
};
template <class A, class B> struct pair
{
    A first;
    B second;
};
} // namespace std
namespace stdext
{
template <class T> struct hash_compare
{
    hash_compare()
    {
    }
};
template <class K, class V> class hash_map
{
  public:
    int pad[10];
    __declspec(noinline) hash_map(
        const hash_compare<K> &traits = hash_compare<K>(),
        const std::allocator<std::pair<const K, V> > &alloc = std::allocator<std::pair<const K, V> >())
    {
        pad[0] = 0;
    }
    ~hash_map();
};
} // namespace stdext
namespace Graphics
{
class IResourceVisitable;
class MaterialObject;
} // namespace Graphics
namespace GraphicsStructures
{
namespace Morph
{
class NodeInfo : public Graphics::IMemoryFootprint
{
  public:
    virtual void GetMemoryFootprint(int *, int *);
    __forceinline void CopyResource(const NodeInfo &other)
    {
        unk10 = other.unk10;
        unk14 = other.unk14;
        unk18 = other.unk18;
        unk1C = other.unk1C;
        material = other.material;
    }
    float unk4, unk8, unkC;
    Graphics::IResourceVisitable *unk10;
    int unk14, unk18;
    bool unk1C;
    Graphics::MaterialObject *material;
};
} // namespace Morph
} // namespace GraphicsStructures
template <class T> class StringMap
{
  public:
    stdext::hash_map<std::wstring, T> map;
    std::wstring name;
    T defaultValue;
    StringMap(T value);
};
// FUNCTION: 0x0056B040
template <> StringMap<GraphicsStructures::Morph::NodeInfo>::StringMap(GraphicsStructures::Morph::NodeInfo value)
{
    defaultValue.unk4 = value.unk4;
    defaultValue.unk8 = value.unk8;
    defaultValue.unkC = value.unkC;
    defaultValue.CopyResource(value);
}
