#include <vector>
#include "Graphics/MaterialStateManager.h"  // verified class header (tools/adopt.py)
#include "Stub.h"
#include "G2DA.h"

namespace Graphics {
    struct MaterialShader;
}

namespace Graphics {
    void* __cdecl GetCurrentDriver();
}

__forceinline bool ColumnCountsDiffer(void* a, void* b)
{
    Stub* sa = (Stub*)a;
    G2DA* ga = (G2DA*)sa->GetDword_0x0();
    unsigned ca = ga->G2DA::GetColumnCount();
    Stub* sb = (Stub*)b;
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
    if (*(int*)&shader == 0 || ((G2DA*)((Stub*)&shader)->GetDword_0x0())->G2DA::GetColumnCount() != ((G2DA*)((Stub*)safePointer)->GetDword_0x0())->G2DA::GetColumnCount()) {
        shader.operator=(*(Multithreading::SynchSafePointer<MaterialVertexShader>*)safePointer);
        shader.MakeWeak();
        CreateDeviceStates(safePointer);
    }
    static MaterialStateManager* s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&self);
    return true;
}
