#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
namespace Stub {
    struct Stub {
        int GetDword_0x0();
        bool GetByte_0x10();
    };
}

namespace D3DDriver {
    struct D3DBatchIndex {
        int vfunction8();
    };
}

namespace Multithreading {

}

namespace Graphics {
    struct ResourceHandle {
        int pad0[2];
        void operator=(const Graphics::MaterialObjectManager::Handle& h);
    };



    class MaterialObjectInstance {
    public:
        char pad0[4];
        ResourceHandle res;
        void* semantic;
        void SetMaterialObject(void* objectHandle);
    };
}

// FUNCTION: 0x004F49B0
void Graphics::MaterialObjectInstance::SetMaterialObject(void* objectHandle)
{
    int d = ((Stub::Stub*)objectHandle)->GetDword_0x0();
    if (!((Stub::Stub*)d)->GetByte_0x10()) {
        MaterialObjectManager* m = MaterialObjectManager::Get();
        void* name = MaterialObjectManager::GetDefaultMaterialName();
        res.operator=(m->GetObject(name));
    } else {
        res.operator=(*(Graphics::MaterialObjectManager::Handle*)objectHandle);
    }
    int d2 = ((Stub::Stub*)&res)->GetDword_0x0();
    semantic = (void*)((D3DDriver::D3DBatchIndex*)d2)->vfunction8();
}
