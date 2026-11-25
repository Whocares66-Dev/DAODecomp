#include <string.h>
#include "Graphics/MaterialObjectInstance.h"

struct Stub { void SetDword_0x18(void* obj); };  // 0x004F25A0, the linker-folded setter (stateOverride.instance)

int Graphics::MaterialObjectInstance::s_constructDestructCount;

// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void* material_object)
    : materialObject(0), semantic(0), flag10(1), passBlocks(0), inst44(0), unk48(0),
      textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void*)material_object);
    ((::Stub*)&stateOverride)->SetDword_0x18(this);
    s_constructDestructCount = s_constructDestructCount + 1;
    memset(unk14, 0, sizeof(unk14));
}
