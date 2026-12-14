// The original translation unit of the object 0x004FBB30..0x004FCBE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialStateBuilderXML2.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <string.h>
#include <utility>
#include <vector>

// FUNCTION: 0x00ACF0C0 `dynamic initializer for 's_fileExtension''
// FUNCTION: 0x00AD5A20 `dynamic atexit destructor for 's_fileExtension''
static const ECBase::ECString s_fileExtension(L".xml");

// FUNCTION: 0x00ACF0E0 `dynamic initializer for 'Graphics::MaterialStateManager::s_defaultStateName''
// FUNCTION: 0x00AD5A30 `dynamic atexit destructor for 'Graphics::MaterialStateManager::s_defaultStateName''
ECBase::ECString Graphics::MaterialStateManager::s_defaultStateName(L"DefaultState.sta");

// FUNCTION: 0x00ACF100 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::s_default''
// FUNCTION: 0x00AD5A40 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::s_default''
template <>
Multithreading::SynchSafePointer<Graphics::MaterialState> ECBase::ECDynArray<
    Multithreading::SynchSafePointer<Graphics::MaterialState> >::s_default(0);

// FUNCTION: 0x00ACF120 `dynamic initializer for 'ECBase::ECDynArray<Graphics::DeviceStatePair>::s_default''
template <>
Graphics::DeviceStatePair ECBase::ECDynArray<Graphics::DeviceStatePair>::s_default = Graphics::DeviceStatePair();

// From src/Rendering/0x004FBB30_Graphics_MaterialStateManager_BeginState.cpp
// FUNCTION: 0x004FBB30
void Graphics::MaterialStateManager::BeginState(Multithreading::SynchSafePointer<MaterialState> *statePtr)
{
    if (currentState.IsValid())
    {
        if (statePtr->Get()->GetSerial() == currentState.Get()->GetSerial())
        {
            if (activeSamplerMask == statePtr->Get()->samplerMask)
            {
                return;
            }
        }
    }
    unsigned char *t = previousRenderStateOverrides;
    previousRenderStateOverrides = renderStateOverrides;
    renderStateOverrides = t;
    memset(t, 0, sizeof(renderStateOverrideBuffers[0]));
    unsigned char *u = previousSamplerStateOverrides;
    previousSamplerStateOverrides = samplerStateOverrides;
    samplerStateOverrides = u;
    memset(u, 0, sizeof(samplerStateOverrideBuffers[0]));
}

// From src/Rendering/0x004FBBD0_Graphics_MaterialStateManager_LoadDefaults.cpp
// FUNCTION: 0x004FBBD0
void Graphics::MaterialStateManager::LoadDefaults()
{
    for (int i = 0; i < 51; ++i)
        defaultRenderStates[i] = INT_MAX;
    for (int column = 0; column < 12; ++column)
    {
        for (int row = 0; row < 16; ++row)
            defaultSamplerStates[row][column] = INT_MAX;
    }

    memset(renderStateOverrideBuffers, 0, sizeof(renderStateOverrideBuffers));
    memset(samplerStateOverrideBuffers, 0, sizeof(samplerStateOverrideBuffers));
    renderStateOverrides = renderStateOverrideBuffers[0];
    previousRenderStateOverrides = renderStateOverrideBuffers[1];
    samplerStateOverrides = samplerStateOverrideBuffers[0];
    previousSamplerStateOverrides = samplerStateOverrideBuffers[1];

    if (defaultState.IsValid())
    {
        ECBase::ECDynArray<DeviceStatePair> &states = defaultState.Get()->GetDeviceStates();
        int stateCount = states.size();
        for (int i = 0; i < stateCount; ++i)
        {
            defaultRenderStates[states[i].first] = states[i].second;
        }

        typedef ECBase::ECDynArray<MaterialSamplerState> Entries;
        MaterialState *material = defaultState.Get();
        Entries &entries = material->GetSamplerStates();
        int entryCount = entries.size();
        for (int i = 0; i < entryCount; ++i)
        {
            if (!entries[i].useSamplerName)
                defaultSamplerStates[entries[i].samplerStage][entries[i].samplerState] = entries[i].samplerStateValue;
        }
    }
}

// From
// src/Rendering/0x004FBE30_Graphics_MaterialStateManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004FBE30
void Graphics::MaterialStateManager::GetMemoryFootprint(int *main, int *other)
{
    *main = 0;
    *other = 0;
    *main += sizeof(MaterialStateManager);
    *main += s_fileExtension.size() * sizeof(wchar_t);
    *main += s_defaultStateName.size() * sizeof(wchar_t);
    unsigned count = registeredStates.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        Multithreading::SynchSafePointer<MaterialState> &state = registeredStates[i];
        if (state.IsValid())
        {
            int stateBytes, stateOther;
            state.Get()->GetMemoryFootprint(&stateBytes, &stateOther);
            *main += stateBytes;
            *other += stateOther;
        }
    }
}

// From src/Rendering/0x004FBFF0_Graphics_MaterialStateManager_ApplyState.cpp
// FUNCTION: 0x004FBFF0
void Graphics::MaterialStateManager::ApplyState(Multithreading::SynchSafePointer<MaterialState> *statePtr)
{
    MaterialSamplerState *samplerBegin;
    MaterialSamplerState *samplerEnd;
    statePtr->Get()->GetSamplerStates().GetRange(&samplerBegin, &samplerEnd);

    DeviceStatePair *renderBegin;
    DeviceStatePair *renderEnd;
    statePtr->Get()->GetDeviceStates().GetRange(&renderBegin, &renderEnd);

    GraphicsDriver *driver = GetCurrentDriver();
    graphicsDriver = driver;

    if (forceSeparateAlphaBlend != 0)
    {
        currentState = 0;
        activeSamplerMask = -1;
    }

    unsigned int id = statePtr->Get()->samplerMask;
    if (currentState.IsValid())
    {
        if (statePtr->Get()->GetSerial() == currentState.Get()->GetSerial() && activeSamplerMask == id)
        {
            return;
        }
    }

    activeSamplerMask = id;
    currentState = *statePtr;
    currentState.MakeWeak();

    DeviceStatePair *it = renderBegin;
    DeviceStatePair *renderEndCopy = renderEnd;
    for (; it != renderEndCopy; ++it)
    {
        renderStateOverrides[it->first] = (defaultRenderStates[it->first] != it->second);
        driver->SetRenderState(it->first, it->second);
    }

    for (MaterialSamplerState *it = samplerBegin; it != samplerEnd; ++it)
    {
        if (it->useSamplerName == 0)
        {
            int &s = it->samplerState;
            samplerStateOverrides[it->samplerStage * 12 + s] =
                (defaultSamplerStates[it->samplerStage][s] != it->samplerStateValue);
            driver->SetSamplerState(it->samplerStage, s, it->samplerStateValue);
        }
        else
        {
            unsigned short index = it->samplerIndex;
            if (index != 0xffff)
            {
                samplerStateOverrides[index * 12 + it->samplerState] =
                    (defaultSamplerStates[index][it->samplerState] != it->samplerStateValue);
                driver->SetSamplerState(index, it->samplerState, it->samplerStateValue);
            }
        }
    }

    for (int i = 0; i < 51; ++i)
    {
        if (defaultRenderStates[i] != INT_MAX && previousRenderStateOverrides[i] != 0 && renderStateOverrides[i] == 0)
        {
            driver->SetRenderState(i, defaultRenderStates[i]);
        }
    }

    for (int stage = 0; stage < 16; ++stage)
    {
        for (int type = 0; type < 12; ++type)
        {
            int idx = stage * 12 + type;
            if (defaultSamplerStates[stage][type] != INT_MAX && previousSamplerStateOverrides[idx] != 0 &&
                samplerStateOverrides[idx] == 0)
            {
                driver->SetSamplerState(stage, type, defaultSamplerStates[stage][type]);
            }
        }
    }

    if (forceSeparateAlphaBlend != 0)
    {
        driver->SetRenderState(0x2f, 1);
        driver->SetRenderState(0x32, 0x32);
        driver->SetRenderState(0x30, 9);
        driver->SetRenderState(0x31, 9);
    }
}

// From src/Rendering/0x004FC2C0_Graphics_MaterialStateManager_SetState.cpp
// FUNCTION: 0x004FC2C0
void Graphics::MaterialStateManager::SetState(Multithreading::SynchSafePointer<MaterialState> *state)
{
    BeginState(state);
    ApplyState(state);
}

// From
// src/Rendering/0x004FC310_Graphics_MaterialStateManager_MaterialStateManager.cpp
// FUNCTION: 0x004FC310
Graphics::MaterialStateManager::~MaterialStateManager()
{
}

// From src/Rendering/0x004FC480_Graphics_MaterialStateManager_Shutdown.cpp
// FUNCTION: 0x004FC480
void Graphics::MaterialStateManager::Shutdown()
{
    if (defaultState.IsValid())
    {
        defaultState = 0;
    }
    const unsigned count = registeredStates.InlineSize();
    for (unsigned n = count; n != 0;)
    {
        --n;
        if (!registeredStates[n].IsValid())
        {
            registeredStates.RemoveAt(n);
        }
    }
}

// From src/Rendering/0x004FC4F0_Graphics_MaterialStateManager_PurgeExpired.cpp
// FUNCTION: 0x004FC4F0
void Graphics::MaterialStateManager::PurgeExpired()
{
    const unsigned count = registeredStates.InlineSize();
    for (unsigned index = count; index != 0;)
    {
        --index;
        if (!registeredStates[index].IsValid())
            registeredStates.RemoveAt(index);
    }
}

// From src/Rendering/0x004FC6B0_Graphics_MaterialStateManager_Register.cpp
// FUNCTION: 0x004FC6B0
void Graphics::MaterialStateManager::Register(Multithreading::SynchSafePointer<Graphics::MaterialState> state)
{
    registeredStates.push_back(state);
    registeredStates.Back().MakeWeak();
}

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x004FC720
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateManager::Load(
    const ECBase::ECString *name, GraphicsDriver *device)
{
    ECBase::ECString fileName(*name);
    fileName.append(s_fileExtension);
    if (fileName.length() > 32)
    {
        fileName = s_defaultStateName + s_fileExtension;
    }
    else if (!IsValidResourceName(fileName))
    {
        fileName = s_defaultStateName + s_fileExtension;
    }

    Multithreading::SynchSafePointer<MaterialState> result(0);
    Resources resource = Resources::Find(fileName, DAT_00AF046C);
    if (resource.resource)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(resource.Data(), resource.Size());
        MaterialStateBuilderXML2 *builder = new MaterialStateBuilderXML2(parser, device);
        bool parsed = parser->Parse();
        if (parsed == true)
            result = builder->TakeResult();
        XMLParser2::DestroyXMLParser(parser);
        delete builder;
    }

    if (result.IsValid())
    {
        if (*result.Get()->GetName() != name)
            result.Get()->SetName(*name);
        Register(result);
    }
    return result;
}

// From src/Rendering/0x004FC960_Graphics_MaterialStateManager_FindOrLoad.cpp
// FUNCTION: 0x004FC960
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateManager::FindOrLoad(
    const ECBase::ECString *name)
{
    unsigned count = registeredStates.size();
    for (unsigned i = 0; i < count; ++i)
    {
        Multithreading::SynchSafePointer<MaterialState> *e = &registeredStates[i];
        if (e->IsValid())
        {
            if (*e->Get()->GetName() == *name)
            {
                Multithreading::SynchSafePointer<MaterialState> p(*e);
                p.MakeStrong();
                return p;
            }
        }
    }
    Multithreading::SynchSafePointer<MaterialState> q = Load(name, graphicsDriver);
    q.MakeStrong();
    return q;
}

// From
// src/Rendering/0x004FCA90_Graphics_MaterialStateManager_MaterialStateManager.cpp
// FUNCTION: 0x004FCA90
Graphics::MaterialStateManager::MaterialStateManager() : registeredStates(0), defaultState(0), currentState(0)
{
    activeSamplerMask = -1;
    forceSeparateAlphaBlend = 0;
    graphicsDriver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (graphicsDriver != 0)
    {
        defaultState = FindOrLoad(&s_defaultStateName);
        LoadDefaults();
    }
}

// From src/Rendering/0x004FCB70_Graphics_MaterialStateManager_Get.cpp
// FUNCTION: 0x00AD5A50 `Graphics::MaterialStateManager::Get'::`2'::`dynamic atexit destructor for 's_instance''

// FUNCTION: 0x004FCB70
Graphics::MaterialStateManager *Graphics::MaterialStateManager::Get()
{
    static MaterialStateManager s_instance;
    return &s_instance;
}
