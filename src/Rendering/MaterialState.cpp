#include "Graphics/MaterialState.h"
#include <vector>
#include "Graphics/MaterialStateManager.h"
#include "Stub.h"
#include "G2DA.h"

template<> void std::vector<Graphics::DeviceStatePair>::push_back(const Graphics::DeviceStatePair& value);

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

// FUNCTION: 0x004F93A0
bool Graphics::MaterialState::IsValid()
{
    return valid;
}

// From src/Rendering/0x004FA100_Graphics_MaterialState_GetMemoryFootprint.cpp
// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int* main, int* other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + 0x9c;
    *main = *main + name.size() * 2;
    int dc = deviceStates.InlineSize();
    int sc = samplerStates.InlineSize();
    *main = *main + dc * 8 + sc * 0x44;
}

// From src/Rendering/0x004FA480_Graphics_MaterialState_AddDeviceStatePair.cpp
// FUNCTION: 0x004FA480
void Graphics::MaterialState::AddDeviceStatePair(void* pair)
{
    deviceStates.push_back(*static_cast<const DeviceStatePair*>(pair));
}

// From src/Rendering/0x004FA8C0_Graphics_MaterialState_SetMaterialObject.cpp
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

// From src/Rendering/0x004FB6B0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(void* device)
{
    shader = 0;
    driver = device;
    valid = true;
    serial = s_nextId;
    s_nextId++;
    self = this;
    word50 = 0;
}

// From src/Rendering/0x004FB7E0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB7E0
Graphics::MaterialState::~MaterialState()
{
    deviceStates.Clear(false);
    samplerStates.Clear(false);
}
