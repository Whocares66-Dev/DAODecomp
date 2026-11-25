#include "Multithreading/SynchSafePointer.h"
#include <map>
#include "Graphics/MaterialParameterNames.h"


namespace Multithreading {
}

namespace Graphics {

struct MaterialObject {
    char pad0[0x78];
    std::map<unsigned int, Multithreading::SynchSafePointer<void>> textureDefaults;
    void SetTextureParameter(unsigned int name, void* texture);
};
}

// FUNCTION: 0x00502800
void Graphics::MaterialObject::SetTextureParameter(unsigned int name, void* texture)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = names->GetOrAddId((void*)name);
    Multithreading::SynchSafePointer<void>& h = textureDefaults[name];
    h = texture;
}
