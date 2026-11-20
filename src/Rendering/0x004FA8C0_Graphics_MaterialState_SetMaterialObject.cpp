namespace Stub {
    struct Stub {
        int GetDword_0x0();
    };
}

namespace G2DA {
    struct G2DA {
        unsigned GetColumnCount();
    };
}

namespace Graphics {
    struct MaterialShader;
}

namespace Multithreading {
    template<class T> class SynchSafePointer {
    public:
        int pad0[2];
        ~SynchSafePointer() {}
        SynchSafePointer<T>& operator=(const SynchSafePointer& other);
        void MakeWeak();
    };
}

namespace Graphics {
    void* __cdecl GetCurrentDriver();

    class MaterialStateManager {
    public:
        static MaterialStateManager* Get();
        void SetState(void* state);
    };

    struct MaterialState {
        char pad0[0x48];
        void* driver;
        char pad1[8];
        Multithreading::SynchSafePointer<MaterialShader> safePtr;
        int stateData;

        void CreateDeviceStates(void* material);
        bool SetMaterialObject(void* safePointer);
    };
}

__forceinline bool ColumnCountsDiffer(void* a, void* b)
{
    Stub::Stub* sa = (Stub::Stub*)a;
    G2DA::G2DA* ga = (G2DA::G2DA*)sa->GetDword_0x0();
    unsigned ca = ga->GetColumnCount();
    Stub::Stub* sb = (Stub::Stub*)b;
    G2DA::G2DA* gb = (G2DA::G2DA*)sb->GetDword_0x0();
    unsigned cb = gb->GetColumnCount();
    return ca != cb;
}

// FUNCTION: 0x004FA8C0
bool Graphics::MaterialState::SetMaterialObject(void* safePointer)
{
    driver = GetCurrentDriver();
    if (driver == 0 || *(int*)safePointer == 0) {
        return false;
    }
    if (*(int*)&safePtr == 0 || ((G2DA::G2DA*)((Stub::Stub*)&safePtr)->GetDword_0x0())->GetColumnCount() != ((G2DA::G2DA*)((Stub::Stub*)safePointer)->GetDword_0x0())->GetColumnCount()) {
        safePtr.operator=(*(Multithreading::SynchSafePointer<MaterialShader>*)safePointer);
        safePtr.MakeWeak();
        CreateDeviceStates(safePointer);
    }
    static MaterialStateManager* s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&stateData);
    return true;
}
