#include "Graphics/MaterialPass.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialShaderManager.h"
#include "Renderer/FrameBufferResource.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialVertexShader.h"
#include "Stub.h"

namespace Graphics
{
GraphicsDriver *__cdecl GetCurrentDriver();
bool __cdecl ProvideShaderParameter(MaterialParam *param, void *context, void *block);
} // namespace Graphics

extern unsigned int g_materialApplyGeneration;
extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

int Graphics::MaterialPass::s_frameStat;
void *Graphics::MaterialPass::s_parameterPoolBlock;
unsigned int Graphics::MaterialPass::s_parameterPoolUsed;
ECBase::ECDynArray<void *> Graphics::MaterialPass::s_parameterPoolFullBlocks;

template <> void std::vector<void *>::push_back(void *const &_Val);
template <> bool std::vector<void *>::empty() const;

// FUNCTION: 0x00503950
ResourceHandle *Graphics::MaterialPass::GetStateBlockRef()
{
    return reinterpret_cast<ResourceHandle *>(&state);
}

// FUNCTION: 0x00503960
Graphics::VertexStreamMask *Graphics::MaterialPass::GetVertexStreamMask()
{
    return &vertexStreamMask;
}

// FUNCTION: 0x00503980
void *Graphics::MaterialPass::SetVertexShaderName(const std::wstring &name)
{
    return &(vertexShaderName = reinterpret_cast<const ECBase::ECString &>(name));
}

// FUNCTION: 0x00503990
void *Graphics::MaterialPass::SetPixelShaderName(const std::wstring &name)
{
    return &(pixelShaderName = reinterpret_cast<const ECBase::ECString &>(name));
}

// FUNCTION: 0x005039A0
bool Graphics::MaterialPass::HasVertexStream(int usage)
{
    return vertexStreamMask.HasUsage(usage);
}

// FUNCTION: 0x005039B0
void __cdecl Graphics::MaterialPass::ResetFrameStat()
{
    s_frameStat = 0;
}

// FUNCTION: 0x00503B50
void *Graphics::MaterialPass::FindStateBlockEntry(int stateId)
{
    return state.Get()->FindDeviceState(stateId);
}

// FUNCTION: 0x00503B70
void Graphics::MaterialPass::VisitShaders(void *visitor)
{
    if (vertexShader.target != 0)
    {
        vertexShader.Get()->ApplyParameters(visitor);
    }
    if (pixelShader.target != 0)
    {
        pixelShader.Get()->ApplyParameters(visitor);
    }
}

// Both shader types use the same linker-folded device handle getter.
// FUNCTION: 0x00503BB0
void *Graphics::MaterialPass::GetVertexShaderHandle()
{
    return reinterpret_cast<void *>(reinterpret_cast<Stub *>(vertexShader.Get())->GetDword_0x34());
}

// FUNCTION: 0x00503BC0
void *Graphics::MaterialPass::GetPixelShaderHandle()
{
    return reinterpret_cast<void *>(reinterpret_cast<Stub *>(pixelShader.Get())->GetDword_0x34());
}

// FUNCTION: 0x00503D40
void Graphics::MaterialPass::ApplyParameter(void *binding, void *block)
{
    static_cast<MaterialParam *>(binding)->Apply(GetVertexShaderHandle(), GetPixelShaderHandle(), block,
                                                 Graphics::GetCurrentDriver());
}

// FUNCTION: 0x00503D80
void Graphics::MaterialPass::SetRequiredStreams(void *names)
{
    ECBase::ECDynArray<ECBase::ECString> *arr = static_cast<ECBase::ECDynArray<ECBase::ECString> *>(names);
    ECBase::ECString *s;

    unsigned count = arr->size();
    while (count)
    {
        --count;
        s = &(*arr)[count];

        if (s->EqualsNoCase(L"POSITION"))
            vertexStreamMask.AddUsage(0);
        else if (s->EqualsNoCase(L"BLENDWEIGHT"))
            vertexStreamMask.AddUsage(1);
        else if (s->EqualsNoCase(L"BLENDINDICES"))
            vertexStreamMask.AddUsage(2);
        else if (s->EqualsNoCase(L"NORMAL"))
            vertexStreamMask.AddUsage(3);
        else if (s->EqualsNoCase(L"PSIZE"))
            vertexStreamMask.AddUsage(4);
        else if (s->EqualsNoCase(L"TANGENT"))
            vertexStreamMask.AddUsage(6);
        else if (s->EqualsNoCase(L"BINORMAL"))
            vertexStreamMask.AddUsage(7);
        else if (s->EqualsNoCase(L"TESSFACTOR"))
            vertexStreamMask.AddUsage(8);
        else if (s->EqualsNoCase(L"POSITIONT"))
            vertexStreamMask.AddUsage(9);
        else if (s->EqualsNoCase(L"FOG"))
            vertexStreamMask.AddUsage(0xb);
        else if (s->EqualsNoCase(L"DEPTH"))
            vertexStreamMask.AddUsage(0xc);
        else if (s->EqualsNoCase(L"SAMPLE"))
            vertexStreamMask.AddUsage(0xd);
        else
        {
            bool c = s->CheckedSubstring(0, 5).EqualsNoCase(L"COLOR");
            if (c)
            {
                ECBase::ECString b = s->CheckedSubstring(5, -1);
                int v = 0;
                if (b.size() > 0)
                    v = b.WideToLongSigned();
                vertexStreamMask.AddColor(v);
            }
            else
            {
                bool d = s->CheckedSubstring(0, 8).EqualsNoCase(L"TEXCOORD");
                if (d)
                {
                    ECBase::ECString b = s->CheckedSubstring(8, -1);
                    int v = 0;
                    if (b.size() > 0)
                        v = b.WideToLongSigned();
                    vertexStreamMask.AddTexCoord(v);
                }
            }
        }
    }
}

// FUNCTION: 0x005040F0
bool Graphics::MaterialPass::Validate()
{
    if (vertexShaderName.empty())
        valid = false;
    if (pixelShaderName.empty())
        valid = false;
    if (!state.IsValid() || !state.Get()->IsValid())
        valid = false;

    unsigned int count = artParameters.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialArtParameter *a = artParameters[i];
        if (a != 0)
        {
            if (!a->IsValid())
                valid = false;
            for (unsigned int j = i + 1; j < count; ++j)
            {
                MaterialArtParameter *b = artParameters[j];
                if (*static_cast<ECBase::ECString *>(a->GetName()) == *static_cast<ECBase::ECString *>(b->GetName()))
                    valid = false;
                if (a->GetType() == 0 && b->GetType() == 0 &&
                    static_cast<unsigned char>(static_cast<MaterialArtTexture *>(a)->HasSameStage(b)))
                    valid = false;
            }
        }
    }
    return valid;
}

// FUNCTION: 0x00504230
void Graphics::MaterialPass::GetMemoryFootprint(int *size, int *shared)
{
    int *total = size;
    int *common = shared;
    *total = 0;
    *common = 0;
    *total += 0x114;
    {
        int count = artParameters.size();
        int i = 0;
        if (count > 0)
        {
            do
            {
                (*artParameters.GetOrDefault(i))
                    ->GetMemoryFootprint(reinterpret_cast<int *>(&size), reinterpret_cast<int *>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field78.size();
        int i = 0;
        if (count > 0)
        {
            do
            {
                (*field78.GetOrDefault(i))
                    ->GetMemoryFootprint(reinterpret_cast<int *>(&size), reinterpret_cast<int *>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
    {
        int count = field88.size();
        int i = 0;
        if (count > 0)
        {
            do
            {
                (*field88.GetOrDefault(i))
                    ->GetMemoryFootprint(reinterpret_cast<int *>(&size), reinterpret_cast<int *>(&shared));
                *total += reinterpret_cast<unsigned>(size);
                *common += reinterpret_cast<unsigned>(shared);
                ++i;
            } while (i < count);
        }
    }
}

// FUNCTION: 0x005043B0
void Graphics::MaterialPass::AssignParameterRegisters(ECBase::ECDynArray<MaterialParam *> *volatile parameters,
                                                      unsigned int *offset, bool vertex)
{
    ECBase::ECDynArray<MaterialParam *> *list = parameters;
    unsigned int i = 0;
    unsigned int count;
    volatile unsigned int &countSlot = count;
    if (list->RawFirst() == 0)
    {
        countSlot = 0;
    }
    else
    {
        countSlot = (unsigned int)(list->RawLast() - list->RawFirst());
    }
    if (i < count)
    {
        do
        {
            MaterialParam **entry;
            if (list->RawFirst() && i < list->Count())
            {
                // Preserve the checked access before taking the element's address.
                unsigned int size = list->Count();
                switch (unsigned(i < size))
                {
                case 0:
                    _invalid_parameter_noinfo();
                    break;
                }
                MaterialParam **data = list->RawFirst();
                _ReadBarrier();
                entry = &data[i];
            }
            else
            {
                entry = &ECBase::ECDynArray<MaterialParam *>::s_default;
            }
            MaterialParam *parameter = *entry;
            bool unused;
            if (vertex)
            {
                unused = parameter->vertexShaderHandle == 0;
            }
            else
            {
                unused = parameter->pixelShaderHandle == 0;
            }
            if (!unused)
            {
                unsigned int registerCount;
                if (vertex)
                {
                    registerCount = parameter->vertexRegisterCount;
                }
                else
                {
                    registerCount = parameter->pixelRegisterCount;
                }
                switch (parameter->GetType())
                {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6: {
                    unsigned int firstRegister = *offset;
                    *offset = firstRegister + registerCount;
                    list = parameters;
                    if (vertex)
                    {
                        parameter->s10 = (unsigned short)firstRegister;
                    }
                    else
                    {
                        parameter->s16 = (unsigned short)firstRegister;
                    }
                    break;
                }
                default:
                    list = parameters;
                    break;
                }
            }
        } while (++i < count);
    }
}

// FUNCTION: 0x005049B0
void Graphics::MaterialPass::ApplyParameters(void *context, void *block)
{
    void *vs;
    void *ps;
    GraphicsDriver *driver;
    MaterialParam **begin;
    MaterialParam **end;
    fieldB8.GetRange(&begin, &end);
    vs = GetVertexShaderHandle();
    ps = GetPixelShaderHandle();
    driver = GetCurrentDriver();
    MaterialParam **cur = begin;
    if (cur < end)
    {
        do
        {
            MaterialParam *param = *cur;
            if (ProvideShaderParameter(param, context, block))
            {
                param->Apply(vs, ps, block, driver);
            }
            ++cur;
        } while (cur < end);
        begin = cur;
    }
    fieldC8.GetRange(&begin, &end);
    MaterialParam **e = end;
    for (MaterialParam **p = begin; p < e; p = p + 1)
    {
        ProvideShaderParameter(*p, context, block);
    }
}

// FUNCTION: 0x00504D80
void Graphics::MaterialPass::AddParameter(MaterialArtParameter *parameter)
{
    if (parameter != 0)
    {
        artParameters.push_back(parameter);
    }
}

// FUNCTION: 0x00504DA0
void Graphics::MaterialPass::AddBinding(MaterialParam *parameter)
{
    ECBase::ECDynArray<MaterialParam *> *target = parameter->usage < 0x20 ? &field88 : &field78;
    target->push_back(parameter);
}

// FUNCTION: 0x00505C10
unsigned int __cdecl Graphics::MaterialPass::AllocParameterBytes(unsigned int bytes)
{
    static unsigned int s_parameterPoolSize = 0x200000;
    if (s_parameterPoolBlock == 0)
    {
        s_parameterPoolBlock = ::operator new(s_parameterPoolSize);
        s_parameterPoolUsed = 0;
    }
    unsigned int total = s_parameterPoolUsed + bytes;
    if (total >= s_parameterPoolSize)
    {
        unsigned int newSize =
            s_parameterPoolSize + ((s_parameterPoolSize >> 1) > bytes ? (s_parameterPoolSize >> 1) : bytes);
        s_parameterPoolFullBlocks.push_back(s_parameterPoolBlock);
        s_parameterPoolBlock = ::operator new(newSize);
        s_parameterPoolSize = newSize;
    }
    unsigned int old = s_parameterPoolUsed;
    s_parameterPoolUsed = total;
    return old;
}

// FUNCTION: 0x00505C90
void __cdecl Graphics::MaterialPass::ResetParameterPool()
{
    s_parameterPoolUsed = 0;
    if (!s_parameterPoolFullBlocks.empty())
    {
        unsigned int n = s_parameterPoolFullBlocks.InlineSize();
        for (unsigned int i = 0; i < n; ++i)
        {
            void **p = s_parameterPoolFullBlocks.GetOrDefault(i);
            operator delete(*p);
        }
        s_parameterPoolFullBlocks.Clear(false);
    }
}

// FUNCTION: 0x00505ED0
void Graphics::MaterialPass::Rebind()
{
    unk4C = reinterpret_cast<Stub *>(vertexShader.Get())->GetDword_0x34();
    unk50 = reinterpret_cast<Stub *>(pixelShader.Get())->GetDword_0x34();
    ResolveParameters();
}

// FUNCTION: 0x005060B0
void Graphics::MaterialPass::SetStateOverride(void *stateHandle)
{
    stateOverride = *static_cast<const Multithreading::SynchSafePointer<MaterialState> *>(stateHandle);
}

// FUNCTION: 0x005060C0
bool Graphics::MaterialPass::ApplyState()
{
    Multithreading::SynchSafePointer<MaterialState> *sp = &stateOverride;
    if (sp->target == 0)
    {
        return state.Get()->SetMaterialObject(&pixelShader);
    }
    bool r = sp->Get()->SetMaterialObject(&pixelShader);
    *sp = 0;
    return r;
}

// FUNCTION: 0x00506110
bool Graphics::MaterialPass::LoadVertexShader()
{
    unk4C = 0;
    if (vertexShader.target == 0 && !vertexShaderName.empty())
    {
        MaterialShaderManager *manager = MaterialShaderManager::Get();
        Multithreading::SynchSafePointer<MaterialShader> shader = manager->GetVertexShader(vertexShaderName);
        if (shader.target != 0)
        {
            shader.Get()->IsValid();
            bool isValid = reinterpret_cast<Renderer::FrameBufferResource *>(shader.Get())->IsValid();
            if (!isValid)
            {
                valid = isValid;
                return false;
            }
            reinterpret_cast<Multithreading::SynchSafePointer<MaterialShader> &>(vertexShader) = shader;
            unk4C = reinterpret_cast<Stub *>(vertexShader.Get())->GetDword_0x34();
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00506200
bool Graphics::MaterialPass::LoadPixelShader()
{
    unk50 = 0;
    if (pixelShader.target == 0 && !pixelShaderName.empty())
    {
        MaterialShaderManager *manager = MaterialShaderManager::Get();
        Multithreading::SynchSafePointer<MaterialShader> shader = manager->GetPixelShader(pixelShaderName);
        if (shader.target != 0)
        {
            shader.Get()->IsValid();
            bool isValid = reinterpret_cast<Renderer::FrameBufferResource *>(shader.Get())->IsValid();
            if (!isValid)
            {
                valid = isValid;
                return false;
            }
            reinterpret_cast<Multithreading::SynchSafePointer<MaterialShader> &>(pixelShader) = shader;
            unk50 = reinterpret_cast<Stub *>(pixelShader.Get())->GetDword_0x34();
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005062F0
void Graphics::MaterialPass::LoadStateBlock(const std::wstring &name)
{
    if (state.target == 0)
    {
        static Graphics::MaterialStateManager *s_stateManager = Graphics::MaterialStateManager::Get();
        Multithreading::SynchSafePointer<Graphics::MaterialState> local = s_stateManager->FindOrLoad(
            const_cast<ECBase::ECString *>(&reinterpret_cast<const ECBase::ECString &>(name)));
        if (local.target != 0)
        {
            Graphics::MaterialState *st = local.Get();
            st->IsValid();
        }
        state = local;
    }
}

// FUNCTION: 0x005063B0
void Graphics::MaterialPass::InitParameterBlock(MaterialParameterBlock *block)
{
    block->Reset();
    block->Allocate(registers);
    block->owner = this;

    unsigned n = fieldF4.InlineSize();
    for (unsigned i = 0; i < n; ++i)
    {
        ParamRange *r = fieldF4.GetOrDefault(i);
        block->AddRange(r->slotOffset, r->startRegister, r->count, r->floatFlag, 1);
    }
    n = field104.InlineSize();
    for (unsigned i = 0; i < n; ++i)
    {
        ParamRange *r = field104.GetOrDefault(i);
        block->AddRange(r->slotOffset, r->startRegister, r->count, r->floatFlag, 0);
    }
}

// FUNCTION: 0x00506520
bool Graphics::MaterialPass::Load()
{
    bool vertexLoaded = LoadVertexShader();
    bool pixelLoaded = LoadPixelShader();
    if (vertexLoaded && pixelLoaded)
        ResolveParameters();
    return vertexLoaded && pixelLoaded;
}

// FUNCTION: 0x00506550
bool Graphics::MaterialPass::Apply(void *batch, void *context, void *drawArg, MaterialParameterBlock *block,
                                   unsigned int force)
{
    MaterialParam **begin;
    MaterialParam **end;
    bool notSame = this != g_lastAppliedMaterialPass;
    fieldA8.GetRange(&begin, &end);
    unsigned int local4C = unk4C;
    unsigned int local50 = unk50;
    GraphicsDriver *device = GetCurrentDriver();
    {
        MaterialParam **it = begin;
        for (; it < end; ++it)
        {
            (*it)->Apply(reinterpret_cast<void *>(local4C), reinterpret_cast<void *>(local50), block, device);
        }
    }
    g_materialApplyGeneration = g_materialApplyGeneration + 1;
    if (g_materialApplyGeneration == 0xffffffff)
    {
        g_materialApplyGeneration = 0;
    }
    ApplyParameters(context, block);
    if (notSame)
    {
        bool b1 = pixelShader.Get()->Bind();
        bool b2 = vertexShader.Get()->Bind();
        if (!(b1 && b2))
            return false;
    }
    else
    {
        if (((unkEC | force) & 1) == 0)
            goto done;
    }
    {
        if (!ApplyState())
            return false;
        unsigned int v = unkEC;
        if (v & 1)
            v = v & 0xfffffffe;
        else
            v = v | 1;
        unkEC = v;
    }
done:
    block->UploadConstantRanges(device);
    device->DrawBatch(static_cast<Graphics::Batch *>(batch), reinterpret_cast<int>(drawArg), 0xffffffff, 0, 0);
    return true;
}

// FUNCTION: 0x00505F20
Graphics::MaterialPass::MaterialPass() : registers(0)
{
    vertexShader = 0;
    pixelShader = 0;
    state = 0;
    unk4C = 0;
    unk50 = 0;
    unkEC = 0;
    valid = true;
}

// FUNCTION: 0x00504C40
Graphics::MaterialPass::~MaterialPass()
{
    artParameters.DeleteAll(false);
    field78.DeleteAll(false);
    field88.DeleteAll(false);
    parameterRequests.DeleteAll(false);
}
