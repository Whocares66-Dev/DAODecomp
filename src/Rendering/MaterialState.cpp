#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>

template <> void std::vector<Graphics::DeviceStatePair>::push_back(const Graphics::DeviceStatePair &value);

namespace Graphics
{
void *GetCurrentDriver();
}

// FUNCTION: 0x004F93A0
bool Graphics::MaterialState::IsValid()
{
    return valid;
}

// From src/Rendering/0x004FA100_Graphics_MaterialState_GetMemoryFootprint.cpp
// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int *main, int *other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + 0x9c;
    *main = *main + name.size() * 2;
    int dc = deviceStates.InlineSize();
    int sc = samplerStates.InlineSize();
    *main = *main + dc * 8 + sc * 0x44;
}

// FUNCTION: 0x004FA270
Graphics::DeviceStatePair *Graphics::MaterialState::FindDeviceState(int state)
{
    unsigned count = deviceStates.InlineSize();
    DeviceStatePair *base = deviceStates.Begin();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (base[i].first == state)
        {
            return base + i;
        }
    }
    return 0;
}

// FUNCTION: 0x004FA430
void Graphics::MaterialState::AddDeviceState(const ECBase::ECString &name, const ECBase::ECString &value)
{
    int state = ParseDeviceStateName(name);
    DeviceStatePair p;
    p.first = state;
    p.second = ParseDeviceStateValue(value);
    if (state != -1 && p.second != -1)
    {
        deviceStates.push_back(p);
    }
}

// From src/Rendering/0x004FA480_Graphics_MaterialState_AddDeviceStatePair.cpp
// FUNCTION: 0x004FA480
void Graphics::MaterialState::AddDeviceStatePair(void *pair)
{
    deviceStates.push_back(*static_cast<const DeviceStatePair *>(pair));
}

// FUNCTION: 0x004FA490
void Graphics::MaterialState::CreateDeviceStates(void *material)
{
    driver = GetCurrentDriver();
    Multithreading::SynchSafePointer<MaterialVertexShader> &shaderRef =
        *static_cast<Multithreading::SynchSafePointer<MaterialVertexShader> *>(material);
    VertexParams *deviceShader = shaderRef.Get()->GetDeviceShader();
    unsigned int count = samplerStates.InlineSize();
    unsigned int i = count;
    unsigned int mask = 0;
    for (; i != 0;)
    {
        --i;
        MaterialSamplerState &entry = samplerStates[i];
        if (entry.useSamplerName == 1)
        {
            int serial = shaderRef.Get()->GetSerial();
            if (entry.samplerIndicesByShader.values.find(serial) == entry.samplerIndicesByShader.values.end())
            {
                int &index = entry.samplerIndicesByShader.values[serial];
                index = static_cast<GraphicsDriver *>(driver)->vfunction69(deviceShader, entry.samplerName);
            }
            entry.samplerIndex = entry.samplerIndicesByShader.values[serial];
            if (static_cast<unsigned short>(entry.samplerIndex) != 0xffff)
                mask |= 1u << static_cast<unsigned short>(entry.samplerIndex);
        }
        else
        {
            mask |= 1u << entry.samplerStage;
        }
    }
    word50 = static_cast<unsigned short>(mask);
}

// From src/Rendering/0x004FA8C0_Graphics_MaterialState_SetMaterialObject.cpp
// FUNCTION: 0x004FA8C0
bool Graphics::MaterialState::SetMaterialObject(void *safePointer)
{
    typedef Multithreading::SynchSafePointer<MaterialVertexShader> ShaderPointer;
    ShaderPointer *candidate = static_cast<ShaderPointer *>(safePointer);
    driver = GetCurrentDriver();
    if (driver == 0 || !candidate->IsValid())
    {
        return false;
    }
    // The shader serial getter folds with G2DA::GetColumnCount at offset 0x2C.
    if (!shader.IsValid() || reinterpret_cast<G2DA *>(shader.Get())->G2DA::GetColumnCount() !=
                                 reinterpret_cast<G2DA *>(candidate->Get())->G2DA::GetColumnCount())
    {
        shader = *candidate;
        shader.MakeWeak();
        CreateDeviceStates(safePointer);
    }
    static MaterialStateManager *s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&self);
    return true;
}

// From src/Rendering/0x004FB6B0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(void *device)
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

// FUNCTION: 0x004FB8B0
void Graphics::MaterialState::AddSamplerState(int stage, const ECBase::ECString &name, const ECBase::ECString &value,
                                              const ECBase::ECString &texture)
{
    MaterialSamplerState entry;
    if (texture.empty())
    {
        entry.useSamplerName = false;
        entry.samplerStage = stage;
    }
    else
    {
        entry.useSamplerName = true;
        entry.samplerName.assign(texture.ToNarrow(), 0, ECBase::PoolCharString::npos);
        entry.samplerIndex = 0;
        entry.samplerStage = 0;
    }
    entry.samplerState = ParseSamplerStateName(name);
    entry.samplerStateValue = ParseSamplerStateValue(value);
    if (entry.samplerState != -1 && entry.samplerStage != -1)
        samplerStates.push_back(entry);
}

#include "D3DDriver/D3DGraphicsDriverManager.h"

// FUNCTION: 0x004FBA20
void Graphics::MaterialState::Clone(void *into)
{
    Multithreading::SynchSafePointer<MaterialState> &copy =
        *static_cast<Multithreading::SynchSafePointer<MaterialState> *>(into);
    GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    copy = new MaterialState(driver);
    copy.Get()->SetName(name);
    copy.Get()->deviceStates = deviceStates;
    copy.Get()->samplerStates = samplerStates;
    copy.Get()->self.MakeWeak();
}

unsigned int Graphics::MaterialState::s_nextId;
