#include <vector>
#include "Graphics/MaterialStateManager.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x54];
    ResourceHandle field54;
    void LoadStateBlock(void* name);
};
}

// FUNCTION: 0x005062F0
void Graphics::MaterialPass::LoadStateBlock(void* name)
{
    if (field54.target == 0) {
        static Graphics::MaterialStateManager* s_stateManager = Graphics::MaterialStateManager::Get();
        Multithreading::SynchSafePointer<Graphics::MaterialState> local = s_stateManager->FindOrLoad((ECBase::ECString*)name);
        if (local.raw != 0) {
            Graphics::MaterialState* st = local.GetDword_0x0();
            st->IsValid();
        }
        field54.operator=(*(const ResourceHandle*)&local);
    }
}
