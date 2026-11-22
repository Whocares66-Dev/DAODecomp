#include <string.h>
#include "Graphics/IMemoryFootprint.h"
// Retain the nontrivial copy constructor used to pass a handle by value.
#define object object); SynchSafePointer(const SynchSafePointer& other
#include "Graphics/TextureParameterMap.h"
#undef object
// Avoid collisions with the native map header's pair and wstring declarations.
#define pair MaterialStatePair
#define wstring MaterialStateWstring
#define MaterialObjectInstance MaterialObjectInstanceParameters
#include "Graphics/MaterialStateOverride.h"
#undef MaterialObjectInstance
#undef wstring
#undef pair

struct Stub { void SetDword_0x18(void* obj); };
namespace Graphics {

struct ProviderMap : std::map<unsigned int, void*> {
    unsigned int defaultKey;
    void* defaultValue;
    ProviderMap() : defaultValue(0) {}
};

class MaterialObjectInstance : public IMemoryFootprint {
public:
    Multithreading::SynchSafePointer<int> imf;
    int unkC;
    unsigned char unk10;
    struct { int a,b,c,d,e,f; } unk14;
    std::vector<unsigned int> vec2c;
    std::pair<MaterialSemantic*, int> pair3c;
    int unk44;
    int unk48;
    TextureParameterMap textureParameters;
    ProviderMap vector4ArrayProviders;
    ProviderMap vector4Providers;
    ProviderMap floatProviders;
    ProviderMap matrixProviders;
    MaterialStateOverride stateOverride;
    static int s_constructDestructCount;

    MaterialObjectInstance(const void* material_object);
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Render();
    virtual void VisitResources(void* sink);
    void SetMaterialObject(void* objectHandle);
};
}

int Graphics::MaterialObjectInstance::s_constructDestructCount;

// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void* material_object)
    : imf(0), unkC(0), unk10(1), vec2c(0), unk44(0), unk48(0),
      vector4ArrayProviders(), vector4Providers(), floatProviders(), matrixProviders(),
      textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void*)material_object);
    ((::Stub*)&stateOverride)->SetDword_0x18(this);
    s_constructDestructCount = s_constructDestructCount + 1;
    memset(&unk14, 0, sizeof(unk14));
}


