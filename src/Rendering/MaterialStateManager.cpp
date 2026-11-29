#include <vector>
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialStateBuilderXML2.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"

#include <utility>
#include "Stub.h"

extern "C" void *memset(void *dst, int value, unsigned int count);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Console
{
class ConsoleString
{
  public:
    int *GetColor();
};
} // namespace Console

extern int DAT_00C31024;

extern int DAT_00C31040;

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void SetRenderState(int state, int value);
    virtual void vfA0();
    virtual void SetSamplerState(int stage, int type, int value);
};
} // namespace Graphics

namespace Graphics
{
GraphicsDriver *__cdecl GetCurrentDriver();
}

struct EightByteElement
{
    int state;
    int value;
};

namespace Graphics
{
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
};
} // namespace D3DDriver

// From src/Rendering/0x004FBB30_Graphics_MaterialStateManager_BeginState.cpp
// FUNCTION: 0x004FBB30
void Graphics::MaterialStateManager::BeginState(void *state)
{
    void *t;
    void *u;
    if (sp1c.target != 0)
    {
        if (((MaterialState *)((Stub *)state)->GetDword_0x0())->GetDword_0x4C() ==
            ((MaterialState *)((Stub *)&sp1c)->GetDword_0x0())->GetDword_0x4C())
        {
            if (activeSamplerMask == *(unsigned short *)((char *)((Stub *)state)->GetDword_0x0() + 0x50))
            {
                return;
            }
        }
    }
    t = previousRenderStateOverrides;
    previousRenderStateOverrides = renderStateOverrides;
    renderStateOverrides = (unsigned char *)t;
    memset(t, 0, 0x33);
    u = previousSamplerStateOverrides;
    previousSamplerStateOverrides = samplerStateOverrides;
    samplerStateOverrides = (unsigned char *)u;
    memset(u, 0, 0xc0);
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

    if (sp14.target)
    {
        Console::ConsoleString *defaultObject = (Console::ConsoleString *)sp14.Get();
        typedef ECBase::ECDynArray<std::pair<int, int> > RenderStates;
        RenderStates &states = *(RenderStates *)defaultObject->GetColor();
        int stateCount = states.size();
        for (int i = 0; i < stateCount; ++i)
        {
            defaultRenderStates[states[i].first] = states[i].second;
        }

        typedef ECBase::ECDynArray<MaterialSamplerState> Entries;
        MaterialState *material = sp14.Get();
        Entries &entries = material->GetAddress_0x38();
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
    *main = *main + 0x5f4;
    *main = *main + DAT_00C31024 * 2;
    *main = *main + DAT_00C31040 * 2;
    unsigned count =
        (IMemoryFootprint_data.RawFirst() == 0)
            ? 0
            : (unsigned)(((char *)IMemoryFootprint_data.RawLast() - (char *)IMemoryFootprint_data.RawFirst()) >> 3);
    for (unsigned i = 0; i < count; ++i)
    {
        int *p;
        int *first = (int *)IMemoryFootprint_data.RawFirst();
        if (i < (first ? (unsigned)(((char *)IMemoryFootprint_data.RawLast() - (char *)first) >> 3) : 0))
        {
            _ReadWriteBarrier();
            p = first + i * 2;
        }
        else
        {
            p = (int *)&ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::s_default;
        }
        if (*p != 0)
        {
            Graphics::IMemoryFootprint *f = (Graphics::IMemoryFootprint *)((Stub *)p)->GetDword_0x0();
            int x;
            int y;
            f->GetMemoryFootprint(&y, &x);
            *main = *main + y;
            *other = *other + x;
        }
    }
}

// From src/Rendering/0x004FBFF0_Graphics_MaterialStateManager_ApplyState.cpp
// FUNCTION: 0x004FBFF0
void Graphics::MaterialStateManager::ApplyState(void *state)
{
    Multithreading::SynchSafePointer<MaterialState> *statePtr =
        (Multithreading::SynchSafePointer<MaterialState> *)state;
    MaterialSamplerState *samplerBegin;
    MaterialSamplerState *samplerEnd;
    statePtr->Get()->GetAddress_0x38().GetRange(&samplerBegin, &samplerEnd);

    EightByteElement *renderBegin;
    EightByteElement *renderEnd;
    ((ECBase::ECDynArray<EightByteElement> *)((Console::ConsoleString *)statePtr->Get())->GetColor())
        ->GetRange(&renderBegin, &renderEnd);

    GraphicsDriver *driver = GetCurrentDriver();
    graphicsDriver = driver;

    if (forceSeparateAlphaBlend != 0)
    {
        sp1c = 0;
        activeSamplerMask = -1;
    }

    unsigned int id = *(unsigned short *)((char *)statePtr->Get() + 0x50);
    if (sp1c.target != 0)
    {
        if (statePtr->Get()->GetDword_0x4C() == sp1c.Get()->GetDword_0x4C() && activeSamplerMask == id)
        {
            return;
        }
    }

    activeSamplerMask = id;
    *(ResourceHandle *)&sp1c = *(const ResourceHandle *)state;
    sp1c.MakeWeak();

    EightByteElement *it = renderBegin;
    EightByteElement *renderEndCopy = renderEnd;
    for (; it != renderEndCopy; ++it)
    {
        renderStateOverrides[it->state] = (defaultRenderStates[it->state] != it->value);
        driver->SetRenderState(it->state, it->value);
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
                    (defaultSamplerStates[index][(volatile int &)it->samplerState] != it->samplerStateValue);
                driver->SetSamplerState(index, it->samplerState, it->samplerStateValue);
            }
        }
    }

    for (int i = 0; i < 0x33; ++i)
    {
        if (defaultRenderStates[i] != 0x7fffffff && previousRenderStateOverrides[i] != 0 &&
            renderStateOverrides[i] == 0)
        {
            driver->SetRenderState(i, defaultRenderStates[i]);
        }
    }

    for (int stage = 0; stage < 16; ++stage)
    {
        for (int type = 0; type < 12; ++type)
        {
            int idx = stage * 12 + type;
            if (defaultSamplerStates[stage][type] != 0x7fffffff && previousSamplerStateOverrides[idx] != 0 &&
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
void Graphics::MaterialStateManager::SetState(void *state)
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

static __forceinline int StateArraySize(
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> > *a)
{
    return a->RawFirst() == 0 ? 0 : (int)(a->RawLast() - a->RawFirst());
}

// From src/Rendering/0x004FC480_Graphics_MaterialStateManager_Shutdown.cpp
// FUNCTION: 0x004FC480
void Graphics::MaterialStateManager::Shutdown()
{
    if (sp14.target != 0)
    {
        sp14 = 0;
    }
    int n = StateArraySize(&IMemoryFootprint_data);
    _ReadWriteBarrier();
    while (n != 0)
    {
        n = n - 1;
        if (IMemoryFootprint_data.GetOrDefault(n)->target == 0)
        {
            IMemoryFootprint_data.RemoveAt(n);
        }
    }
}

// From src/Rendering/0x004FC4F0_Graphics_MaterialStateManager_PurgeExpired.cpp
// FUNCTION: 0x004FC4F0
void Graphics::MaterialStateManager::PurgeExpired()
{
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialState> > *vec = &IMemoryFootprint_data;
    unsigned index = vec->size();
    _ReadWriteBarrier();
    while (index != 0)
    {
        --index;
        if (vec->GetOrDefault(index)->target == 0)
            vec->RemoveAt(index);
    }
}

// From src/Rendering/0x004FC6B0_Graphics_MaterialStateManager_Register.cpp
// FUNCTION: 0x004FC6B0
void Graphics::MaterialStateManager::Register(Multithreading::SynchSafePointer<Graphics::MaterialState> v0)
{
    IMemoryFootprint_data.push_back(v0);
    IMemoryFootprint_data.Back().MakeWeak();
}

// From src/Rendering/0x004FC960_Graphics_MaterialStateManager_FindOrLoad.cpp
// FUNCTION: 0x004FC960
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateManager::FindOrLoad(
    ECBase::ECString *name)
{
    unsigned count = IMemoryFootprint_data.size();
    for (unsigned i = 0; i < count; ++i)
    {
        Multithreading::SynchSafePointer<MaterialState> *e = IMemoryFootprint_data.GetOrDefault(i);
        if (e->target != 0)
        {
            if (((ECBase::ECString *)((Stub *)((Stub *)e)->GetDword_0x0())->GetAddress_0x8())->operator==(*name))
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
Graphics::MaterialStateManager::MaterialStateManager() : IMemoryFootprint_data(0), sp14(0), sp1c(0)
{
    activeSamplerMask = -1;
    forceSeparateAlphaBlend = 0;
    graphicsDriver = reinterpret_cast<GraphicsDriver *>(D3DDriver::D3DGraphicsDriverManager::Get()->vf1C());
    if (graphicsDriver != 0)
    {
        sp14 = FindOrLoad(&s_defaultStateName);
        LoadDefaults();
    }
}

// From src/Rendering/0x004FCB70_Graphics_MaterialStateManager_Get.cpp
// FUNCTION: 0x004FCB70
Graphics::MaterialStateManager *Graphics::MaterialStateManager::Get()
{
    static MaterialStateManager s_instance;
    return &s_instance;
}

namespace Graphics
{
bool __cdecl IsValidResourceName(const ECBase::ECString &name);
}

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2

extern unsigned int DAT_00AF046C;
static const ECBase::ECString s_fileExtension(L".xml");

// FUNCTION: 0x004FC720
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateManager::Load(ECBase::ECString *name,
                                                                                               GraphicsDriver *device)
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
