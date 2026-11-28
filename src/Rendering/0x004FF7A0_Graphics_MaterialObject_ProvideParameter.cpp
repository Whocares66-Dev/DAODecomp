#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
namespace std
{
template <class T> struct vector
{
    unsigned int size();
};
} // namespace std

namespace Math
{
}

namespace ECBase
{
template <class T> struct ECDynArray
{
    T *DataOrNull();
};
} // namespace ECBase

struct Iter
{
    int pad0[2];
    bool found;
};

template <class K, class V> struct Map
{
    void Find(Iter *result, K *key);
    void TryFind(Iter *result, K *key);
    void *ValueOrDefault(const Iter &found) const;
};

namespace Graphics
{
struct ParameterRequest
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual int GetType();
    virtual void vf7();
    virtual void Apply(void *value, int size, void *pass);
    unsigned int key;
};

struct MaterialObject
{
    char pad0[0x78];
    Map<unsigned int, int> textureDefaults;
    char pad1[0x90 - 0x78 - sizeof(Map<unsigned int, int>)];
    Map<unsigned int, Math::VectorUA4f> vector4ArrayDefaults;
    char pad2[0xb0 - 0x90 - sizeof(Map<unsigned int, Math::VectorUA4f>)];
    Map<unsigned int, Math::VectorUA4f> vector4Defaults;
    char pad3[0xd0 - 0xb0 - sizeof(Map<unsigned int, Math::VectorUA4f>)];
    Map<unsigned int, float> floatDefaults;
    char pad4[0xf8 - 0xd0 - sizeof(Map<unsigned int, float>)];
    Map<unsigned int, int> matrixDefaults;
    void ProvideParameter(ParameterRequest *request, void *passBlock);
};
} // namespace Graphics

// FUNCTION: 0x004FF7A0
void Graphics::MaterialObject::ProvideParameter(Graphics::ParameterRequest *request, void *passBlock)
{
    Iter it;
    int size = 0;
    void *value = 0;
    unsigned int key = request->key;
    switch (request->GetType())
    {
    case 0:
        textureDefaults.Find(&it, &key);
        if (it.found)
        {
            value = textureDefaults.ValueOrDefault(it);
            size = 8;
        }
        break;
    case 2:
        vector4Defaults.Find(&it, &key);
        if (it.found)
        {
            value = vector4Defaults.ValueOrDefault(it);
            size = 0x10;
        }
        break;
    case 3:
        vector4ArrayDefaults.Find(&it, &key);
        if (it.found)
        {
            ECBase::ECDynArray<Math::VectorUA4f> *arr =
                (ECBase::ECDynArray<Math::VectorUA4f> *)vector4ArrayDefaults.ValueOrDefault(it);
            value = arr->DataOrNull();
            size = ((std::vector<int> *)arr)->size() << 4;
        }
        break;
    case 1:
        floatDefaults.TryFind(&it, &key);
        if (it.found)
        {
            value = floatDefaults.ValueOrDefault(it);
            size = 4;
        }
        break;
    case 5:
        matrixDefaults.TryFind(&it, &key);
        if (it.found)
        {
            int *p = (int *)matrixDefaults.ValueOrDefault(it);
            value = (void *)*p;
            size = 0x40;
        }
        break;
    case 4:
    case 6:
    case 7:
        break;
    case 8:
        return;
    }
    request->Apply(value, size, passBlock);
}
