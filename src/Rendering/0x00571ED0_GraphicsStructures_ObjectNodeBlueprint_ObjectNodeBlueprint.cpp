#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
namespace Math
{
struct Vector4f
{
    float x, y, z, w;
    Vector4f(bool unitW);
};
} // namespace Math

namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class T> struct vector
{
    int pad[4];
    vector(unsigned int n);
    ~vector();
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    int pad[4];
    ECDynArray(int n);
    ~ECDynArray();
};
} // namespace ECBase

namespace Graphics
{
}

namespace GraphicsStructures
{
class ModelExport;

struct Vec3Zero
{
    float x, y, z;
    Vec3Zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Vec3One
{
    float x, y, z;
    Vec3One()
    {
        x = 1.0f;
        y = 1.0f;
        z = 1.0f;
    }
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint
{
  public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void Instantiate() = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void *morphHandle, const void *weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void *names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void *collector);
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

    Math::Vector4f rotation;
    char pad1[0x20 - 0x14];
    Vec3Zero translation;
    char pad4[0x30 - 0x2C];
    Vec3One scale;
    char pad2[0xC0 - 0x3C];
    std::wstring name;
    std::wstring name2;
    std::vector<unsigned int> children;
    unsigned char soundMaterial;
    char pad3[0x10C - 0x109];
    ECBase::ECDynArray<ModelExport> exportValues;
    void *physicsDescription;
    void *drawBatch;
};

} // namespace GraphicsStructures

// FUNCTION: 0x00571ED0
GraphicsStructures::ObjectNodeBlueprint::ObjectNodeBlueprint()
    : rotation(true), children(0), soundMaterial(0), exportValues(0)
{
    physicsDescription = 0;
    drawBatch = 0;
}
