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
    template<class T> class SynchSafePointer {
    public:
        int pad0[2];
        void Release();
        ~SynchSafePointer() { Release(); }
    };
}

namespace Graphics {
    struct ResourceHandle {
        int pad0[2];
        void operator=(const Multithreading::SynchSafePointer<int>& h);
    };

    class MaterialObjectManager {
    public:
        static MaterialObjectManager* Get();
        static void* GetDefaultMaterialName();
        Multithreading::SynchSafePointer<int> GetObject(void* name);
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
        res.operator=(*(Multithreading::SynchSafePointer<int>*)objectHandle);
    }
    int d2 = ((Stub::Stub*)&res)->GetDword_0x0();
    semantic = (void*)((D3DDriver::D3DBatchIndex*)d2)->vfunction8();
}
