#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
namespace std
{
template <class K, class V> struct map
{
    int pad[5];
    void Find(void *result, unsigned int *key);
    void TryFind(void *result, unsigned int *key);
    void *ValueOrDefault(void *found);
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    int unk0;
    void *first;
    void *last;
    void *DataOrNull();
};
} // namespace ECBase

namespace Math
{
}

namespace Graphics
{
struct ParameterRequest
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int GetType();
    virtual void vf1C();
    virtual void Apply(void *value, int size, void *passBlock);
    unsigned int key;
};

struct ParameterProvider
{
    virtual void vf00();
    virtual void *vf04();
};

struct FindResult
{
    int iter;
    int unk;
    bool found;
};

class MaterialObjectInstance
{
  public:
    char pad0[0x4c];
    std::map<unsigned int, void *> textureParameters;
    char pad60[4];
    std::map<unsigned int, void *> vector4ArrayProviders;
    std::map<unsigned int, void *> vector4Providers;
    std::map<unsigned int, void *> floatProviders;
    std::map<unsigned int, void *> matrixProviders;
    bool ProvideParameter(ParameterRequest *request, void *passBlock);
};
} // namespace Graphics

// FUNCTION: 0x004F3050
bool Graphics::MaterialObjectInstance::ProvideParameter(ParameterRequest *request, void *passBlock)
{
    FindResult r;
    unsigned int key = request->key;
    int type = request->GetType();
    void *value = 0;
    int size = 0;
    switch (type)
    {
    case 0:
        textureParameters.Find(&r, &key);
        if (r.found)
        {
            value = textureParameters.ValueOrDefault(&r);
            size = 8;
        }
        break;
    case 2:
        vector4Providers.TryFind(&r, &key);
        if (r.found)
        {
            value = ((ParameterProvider *)*(void **)vector4Providers.ValueOrDefault(&r))->vf04();
            size = 0x10;
        }
        break;
    case 3:
        vector4ArrayProviders.TryFind(&r, &key);
        if (r.found)
        {
            ECBase::ECDynArray<Math::VectorUA4f> *arr =
                (ECBase::ECDynArray<Math::VectorUA4f> *)((ParameterProvider *)*(
                                                             void **)vector4ArrayProviders.ValueOrDefault(&r))
                    ->vf04();
            value = arr->DataOrNull();
            int count;
            if (arr->first == 0)
                count = 0;
            else
                count = ((int)arr->last - (int)arr->first) >> 4;
            size = count << 4;
        }
        break;
    case 1:
        floatProviders.TryFind(&r, &key);
        if (r.found)
        {
            value = ((ParameterProvider *)*(void **)floatProviders.ValueOrDefault(&r))->vf04();
            size = 4;
        }
        break;
    case 5:
        matrixProviders.TryFind(&r, &key);
        if (r.found)
        {
            value = ((ParameterProvider *)*(void **)matrixProviders.ValueOrDefault(&r))->vf04();
            size = 0x40;
        }
        break;
    default:
        break;
    }
    if (value != 0)
    {
        request->Apply(value, size, passBlock);
        return true;
    }
    return false;
}
