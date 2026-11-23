#include <vector>
#include "Graphics/MaterialStateManager.h"  // verified class header (tools/adopt.py)
namespace Stub {
    struct Stub {
        int GetDword_0x0();
    };
}

// MaterialStateManager already supplies VC8's std::wstring.
#define DAO_G2DA_EXTERNAL_WSTRING
#include "G2DA.h"
#undef DAO_G2DA_EXTERNAL_WSTRING

namespace Graphics {
    struct MaterialShader;
}

namespace Graphics {
    void* __cdecl GetCurrentDriver();
}

__forceinline bool ColumnCountsDiffer(void* a, void* b)
{
    Stub::Stub* sa = (Stub::Stub*)a;
    G2DA* ga = (G2DA*)sa->GetDword_0x0();
    unsigned ca = ga->G2DA::GetColumnCount();
    Stub::Stub* sb = (Stub::Stub*)b;
    G2DA* gb = (G2DA*)sb->GetDword_0x0();
    unsigned cb = gb->G2DA::GetColumnCount();
    return ca != cb;
}

// FUNCTION: 0x004FA8C0
bool Graphics::MaterialState::SetMaterialObject(void* safePointer)
{
    driver = GetCurrentDriver();
    if (driver == 0 || *(int*)safePointer == 0) {
        return false;
    }
    if (*(int*)&safePtr == 0 || ((G2DA*)((Stub::Stub*)&safePtr)->GetDword_0x0())->G2DA::GetColumnCount() != ((G2DA*)((Stub::Stub*)safePointer)->GetDword_0x0())->G2DA::GetColumnCount()) {
        safePtr.operator=(*(Multithreading::SynchSafePointer<MaterialShader>*)safePointer);
        safePtr.MakeWeak();
        CreateDeviceStates(safePointer);
    }
    static MaterialStateManager* s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&stateData);
    return true;
}
