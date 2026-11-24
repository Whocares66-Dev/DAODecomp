#include "Map.h"

namespace Graphics {
    class MaterialParameterNames {
    public:
        unsigned int FindId(void* name);
        static MaterialParameterNames* Get();
    };

    struct FloatProvider {
        virtual void* vf0();
        virtual float* Evaluate();
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x8c];
        Map<unsigned int, FloatProvider*> floatProviders;  // +0x8C, by parameter id (FindValue 0x0051F4F0)
        float* GetFloatParameter(void* name);
    };
}

// FUNCTION: 0x004F2FD0
float* Graphics::MaterialObjectInstance::GetFloatParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (floatProviders.entries.find(id) != floatProviders.entries.end())
        return floatProviders.FindValue(id)->Evaluate();
    return 0;
}
