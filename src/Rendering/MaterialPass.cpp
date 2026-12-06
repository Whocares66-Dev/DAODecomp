// The original translation unit of the object 0x00503950..0x005067A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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
#include "D3DDriver/ShaderConstantTable.h"
#include "Graphics/MaterialArtEffectTexture.h"
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/D3DPixelShader.h"
#include "Graphics/MaterialParamVector4ArrayRef.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/MaterialPassParameterLess.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FrameBufferEffect.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBRenderTargetResource.h"
#include <algorithm>
#include <string.h>
#include "Graphics/MaterialEffectPass.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"
#include "ECBase/ECDynArrayOps.h"

int Graphics::MaterialPass::s_frameStat;

char *Graphics::MaterialPass::s_parameterPoolBlock;

unsigned int Graphics::MaterialPass::s_parameterPoolUsed;

// FUNCTION: 0x00ACF210 `dynamic initializer for 'Graphics::MaterialPass::s_parameterPoolFullBlocks''
// FUNCTION: 0x00AD5B00 `dynamic atexit destructor for 'Graphics::MaterialPass::s_parameterPoolFullBlocks''
ECBase::ECDynArray<char *> Graphics::MaterialPass::s_parameterPoolFullBlocks;

// FUNCTION: 0x00ACF270 `dynamic initializer for 'ECBase::ECDynArray<D3DDriver::ShaderConstant>::s_default''
// FUNCTION: 0x00AD5AD0 `dynamic atexit destructor for 'ECBase::ECDynArray<D3DDriver::ShaderConstant>::s_default''

// FUNCTION: 0x00ACF230 `dynamic initializer for 'ECBase::ECDynArray<Graphics::MaterialParameterBlock::Range>::s_default''
template <>
Graphics::MaterialParameterBlock::Range ECBase::ECDynArray<Graphics::MaterialParameterBlock::Range>::s_default =
    Graphics::MaterialParameterBlock::Range();

// FUNCTION: 0x00ACF250 `dynamic initializer for 'ECBase::ECDynArray<Graphics::ParamRange>::s_default''
template <> Graphics::ParamRange ECBase::ECDynArray<Graphics::ParamRange>::s_default = Graphics::ParamRange();

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    size_t extra = 0;
    size_t current = this->size();
    extra = other->size();
    this->reserve(current + extra);
    this->insert(this->end(), other->begin(), other->end());
}

template <class T> template <class Pred> inline void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

namespace Renderer
{
class RenderContext;

FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

void *__cdecl GetPreallocatedResource(int index);

} // namespace Renderer

namespace Graphics
{
class MaterialParameterBlock;

bool __cdecl ProvideShaderParameter(MaterialParam *param, Renderer::RenderContext *renderContext,
                                    MaterialParameterBlock *block);

} // namespace Graphics
extern unsigned int g_materialApplyGeneration;

extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

template __declspec(noinline) bool std::vector<char *>::empty() const;

typedef ECBase::ECDynArray<Renderer::FrameBufferStage *> StageArray;

// The vector's size and checked start as the exe's inline code computes them.
static __forceinline unsigned StageCount(StageArray &v)
{
    return v.RawFirst() == 0 ? 0 : v.RawLast() - v.RawFirst();
}

static __forceinline Renderer::FrameBufferStage **StageData(StageArray &v, unsigned i)
{
    Renderer::FrameBufferStage **begin = v.RawFirst();
    if (begin != 0 && i < StageCount(v))
    {
        if (begin > v.RawLast())
            _invalid_parameter_noinfo();
        if (begin >= v.RawLast())
            _invalid_parameter_noinfo();
        return begin;
    }
    return 0;
}

// FUNCTION: 0x00439320
ECBase::ECDynArray<Graphics::MaterialArtParameter *> *Graphics::MaterialPass::GetArtParameters()
{
    return &artParameters;
}

// FUNCTION: 0x00503950
Multithreading::SynchSafePointer<Graphics::MaterialState> *Graphics::MaterialPass::GetStateBlockRef()
{
    return &state;
}

// FUNCTION: 0x00503960
Graphics::VertexStreamMask *Graphics::MaterialPass::GetVertexStreamMask()
{
    return &vertexStreamMask;
}

static __forceinline const ECBase::ECString &AsECString(const std::wstring &name)
{
    return reinterpret_cast<const ECBase::ECString &>(name);
}

// FUNCTION: 0x00503970
bool Graphics::MaterialEffectPass::Validate()
{
    return valid;
}

// FUNCTION: 0x00503980
void *Graphics::MaterialPass::SetVertexShaderName(const std::wstring &name)
{
    return &(vertexShaderName = AsECString(name));
}

// FUNCTION: 0x00503990
void *Graphics::MaterialPass::SetPixelShaderName(const std::wstring &name)
{
    return &(pixelShaderName = AsECString(name));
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

// FUNCTION: 0x005039C0
bool Graphics::MaterialPassParameterLess::operator()(MaterialParam *a, MaterialParam *b) const
{
    bool aOn;
    bool bOn;
    if (stage)
    {
        aOn = a->vertexShaderHandle != 0;
    }
    else
    {
        aOn = a->pixelShaderHandle != 0;
    }
    if (stage)
    {
        bOn = b->vertexShaderHandle != 0;
    }
    else
    {
        bOn = b->pixelShaderHandle != 0;
    }
    if (aOn != bOn)
    {
        return aOn;
    }
    if (!aOn)
    {
        goto fallback;
    }
    int ka = a->GetType();
    int kb = b->GetType();
    bool a6 = ka == 6;
    bool b6 = kb == 6;
    bool x;
    if (a6 || ka != 1 && ka != 2 && ka != 3 && ka != 4 && ka != 5)
    {
        x = false;
    }
    else
    {
        x = true;
    }
    bool y;
    if (b6 || kb != 1 && kb != 2 && kb != 3 && kb != 4 && kb != 5)
    {
        y = false;
    }
    else
    {
        y = true;
    }
    bool p = a6 || y;
    bool q = b6 || y;
    if (x != y)
    {
        return x;
    }
    if (p != q)
    {
        return p;
    }
    if (p)
    {
        unsigned aw;
        if (stage)
            aw = a->vertexRegister;
        else
            aw = a->pixelRegister;
        unsigned bw;
        if (stage)
            bw = b->vertexRegister;
        else
            bw = b->pixelRegister;
        return aw < bw;
    }
fallback:
    return (int)a < (int)b;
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
    return vertexShader.Get()->GetDeviceShader();
}

// FUNCTION: 0x00503BC0
void *Graphics::MaterialPass::GetPixelShaderHandle()
{
    return pixelShader.Get()->GetDeviceShader();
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
    int subSize;
    int subShared;
    {
        int count = artParameters.size();
        int i = 0;
        if (count > 0)
        {
            do
            {
                (*artParameters.GetOrDefault(i))->GetMemoryFootprint(&subSize, &subShared);
                *total += subSize;
                *common += subShared;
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
                (*field78.GetOrDefault(i))->GetMemoryFootprint(&subSize, &subShared);
                *total += subSize;
                *common += subShared;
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
                (*field88.GetOrDefault(i))->GetMemoryFootprint(&subSize, &subShared);
                *total += subSize;
                *common += subShared;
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

// FUNCTION: 0x00504470
void Graphics::MaterialParameterBlock::UploadConstantRanges(GraphicsDriver *device)
{
    const unsigned int count = ranges.InlineSize();
    unsigned int i = 0;
    if (count > i)
    {
        do
        {
            Range *range = ranges.GetOrDefault(i);
            device->SetShaderConstants(range->startRegister,
                                       static_cast<char *>(MaterialPass::s_parameterPoolBlock) +
                                           range->slotOffset * 16 + parameterOffset,
                                       range->count, range->vertexStage, range->floatFlag);
            i++;
        } while (i < count);
    }
}

inline __declspec(noinline) ECBase::PoolCharString *Graphics::MaterialArtTexture::GetSamplerName()
{
    return &samplerName;
}

namespace Graphics
{
// FUNCTION: 0x00504660 FindParameterRecord
static bool FindParameterRecord(const ECBase::ECDynArray<D3DDriver::ShaderConstant> &records, const char *name,
                                const D3DDriver::ShaderConstant **out)
{
    unsigned int count = static_cast<unsigned int>(records.size());
    for (unsigned int i = 0; i < count; ++i)
    {
        const D3DDriver::ShaderConstant &rec = records[i];
        if (_stricmp(name, rec.name.c_str()) == 0)
        {
            *out = &rec;
            return true;
        }
    }
    return false;
}

} // namespace Graphics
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
            if (ProvideShaderParameter(param, static_cast<Renderer::RenderContext *>(context),
                                       static_cast<MaterialParameterBlock *>(block)))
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
        ProvideShaderParameter(*p, static_cast<Renderer::RenderContext *>(context),
                               static_cast<MaterialParameterBlock *>(block));
    }
}

// FUNCTION: 0x00504AE0
bool Graphics::MaterialEffectPass::Apply(void *, void *, int, MaterialParameterBlock *, unsigned int)
{
    unsigned count = StageCount(stages);
    Renderer::FrameBufferStage **base = StageData(stages, 0);
    for (unsigned i = 0; i < count; ++i)
        base[i]->RunOwnEvent();
    return true;
}

// FUNCTION: 0x00504C40
Graphics::MaterialPass::~MaterialPass()
{
    artParameters.DeleteAll(false);
    field78.DeleteAll(false);
    field88.DeleteAll(false);
    parameterRequests.DeleteAll(false);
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

// FUNCTION: 0x00504DD0
void Graphics::MaterialParameterBlock::AddRange(unsigned int slotOffset, unsigned int startRegister, unsigned int count,
                                                unsigned char floatFlag, unsigned char vertexStage)
{
    Range range;
    range.slotOffset = slotOffset;
    range.startRegister = startRegister;
    range.count = count;
    // Callers pass the two Boolean representations as bytes.
    memcpy(&range.vertexStage, &vertexStage, sizeof(range.vertexStage));
    memcpy(&range.floatFlag, &floatFlag, sizeof(range.floatFlag));
    ranges.push_back(range);
}

// FUNCTION: 0x00504E10
void Graphics::MaterialParameterBlock::Reset()
{
    parameterOffset = -1;
    ranges.Clear(false);
    owner = 0;
}

// FUNCTION: 0x00504E30
Graphics::MaterialEffectPass::~MaterialEffectPass()
{
    if (effect != 0)
    {
        delete effect;
        effect = 0;
    }
}

static inline bool IsTextureType(int type)
{
    return type == 0 || (type > 6 && type <= 8);
}

// FUNCTION: 0x00504EB0
bool Graphics::MaterialEffectPass::AddStage(const ECBase::ECString &name)
{
    if (effect != 0)
    {
        Renderer::FrameBufferStage *stage = effect->FindStage(name);
        if (stage != 0)
        {
            stages.push_back(stage);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00504F10
void Graphics::MaterialPass::BuildConstantRanges(ECBase::ECDynArray<MaterialParam *> *parameters, bool vertex)
{
    // HACK(0x00504F10): 12-byte holder for index + 1; reproduces the 8 unreferenced frame bytes at [esp+0x2c..0x33].
    struct
    {
        unsigned next;
        unsigned reserved[2];
    } cursor;
    unsigned rangeStart;
    unsigned rangeSlot;
    unsigned rangeEndRegister;
    bool rangeFloatFlag;
    unsigned parameterCount;
    bool &deadVertex = vertex; // HACK(0x00504F10): dead reference; keeps vertex out of a register piece in the fill
                               // block (rangeEnd piece priority) so the range end gets esi.
    rangeEndRegister = ~0u;
    rangeStart = 0;
    rangeSlot = 0;
    rangeFloatFlag = false;
    volatile unsigned &vSlot = rangeSlot; // HACK(0x00504F10): range slot read from its stack slot in the fill block.
    parameterCount = parameters->InlineSize();
    for (unsigned index = 0; parameterCount > index; index = cursor.next)
    {
        MaterialParam *parameter = (*parameters)[index];
        bool floatFlag = false;
        const volatile bool &savedFloat =
            floatFlag; // HACK(0x00504F10): per-arm reload of the float flag (exe: mov dl,[esp+0x10] in the arms).
        bool currentFloat;
        bool skip = false;
        switch (parameter->GetType())
        {
        case 0:
        case 7:
        case 8:
            skip = true;
        case 6: // HACK(0x00504F10): explicit case 6 shapes the jump table/arm blocks like the exe.
            currentFloat = savedFloat;
            break;
        default:
            currentFloat = savedFloat;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            currentFloat = true;
            floatFlag = currentFloat;
            break;
        }

        cursor.next = index + 1;
        bool lastParameter = cursor.next == parameterCount;
        bool skip2;
        if (!skip && !(vertex ? parameter->vertexShaderHandle == 0 : parameter->pixelShaderHandle == 0))
            skip2 = false;
        else if (skip) // HACK(0x00504F10): two identical skip2 = true blocks (merged after colouring) raise skip2's
                       // priority so it gets ecx first.
            skip2 = true;
        else
            skip2 = true;

        unsigned start;
        unsigned count;
        unsigned offset;
        if (vertex)
        {
            start = parameter->vertexRegister;
            count = parameter->vertexRegisterCount;
            offset = parameter->s10;
        }
        else
        {
            start = parameter->pixelRegister;
            count = parameter->pixelRegisterCount;
            offset = parameter->s16;
        }

        bool splitRange = false;
        bool empty = rangeEndRegister == ~0u;
        if (!skip2)
        {
            if (!empty && rangeEndRegister == start && currentFloat == rangeFloatFlag)
            {
                rangeEndRegister += count;
            }
            else if (empty)
            {
                rangeStart = start;
                rangeSlot = offset;
                rangeEndRegister = start + count;
                rangeFloatFlag = currentFloat;
            }
            else
            {
                splitRange = true;
            }
        }
        else if (empty)
        {
            continue;
        }

        if (lastParameter || splitRange)
        {
            ParamRange range;
            range.startRegister = rangeStart;
            range.slotOffset = vSlot;
            range.count = rangeEndRegister - rangeStart;
            range.floatFlag = rangeFloatFlag;
            if (vertex)
            {
                fieldF4.push_back(range);
            }
            else
            {
                field104.push_back(range);
            }

            if (!lastParameter)
            {
                rangeStart = start;
                rangeSlot = offset;
                rangeEndRegister = count + start;
                rangeFloatFlag = floatFlag;
            }
            else if (splitRange)
            {
                // The executable leaves slotOffset unwritten for a split on the final parameter.
                ParamRange finalRange;
                finalRange.startRegister = start;
                finalRange.count = count;
                finalRange.floatFlag = floatFlag;
                if (vertex)
                    fieldF4.push_back(finalRange);
                else
                    field104.push_back(finalRange);
            }
        }
    }
}

// FUNCTION: 0x00505150
void Graphics::MaterialPass::ResolveParameters()
{
    GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    typedef ECBase::ECDynArray<D3DDriver::ShaderConstant> ShaderConstants;
    VertexShader *vs = reinterpret_cast<VertexShader *>(vertexShader.Get()->GetDeviceShader());
    const ShaderConstants *vsRecords = vs->GetConstants();
    PixelShader *ps = reinterpret_cast<PixelShader *>(pixelShader.Get()->GetDeviceShader());
    const ShaderConstants *psRecords = reinterpret_cast<const ShaderConstants *>(ps->GetConstants());

    for (unsigned int listIndex = 0; listIndex < 2; ++listIndex)
    {
        ECBase::ECDynArray<MaterialParam *> *list = listIndex == 0 ? &field88 : &field78;
        for (unsigned int j = 0; j < list->size(); ++j)
        {
            MaterialParam *param = (*list)[j];
            ECBase::PoolCharString narrowName = static_cast<ECBase::ECString *>(param->GetName())->ToNarrow();
            int paramType = param->GetType();
            bool unused = false;
            if (paramType == 0)
            {
                int samplerIndex = driver->vfunction69(GetPixelShaderHandle(), param->GetSamplerName());
                if (static_cast<unsigned short>(samplerIndex) != 0xFFFF)
                {
                    const unsigned short currentIndex = param->GetSamplerIndex();
                    if (currentIndex != static_cast<unsigned short>(samplerIndex))
                    {
                        param->SetSamplerIndex(samplerIndex);
                    }
                }
                else
                {
                    unused = true;
                }
            }
            else
            {
                unsigned int vsHandle = driver->vfunction70(vertexShader.Get()->GetDeviceShader(), narrowName);
                unsigned int psHandle = driver->vfunction70(pixelShader.Get()->GetDeviceShader(), narrowName);
                param->vertexShaderHandle = vsHandle;
                param->pixelShaderHandle = psHandle;
                if (paramType == 1 || paramType == 2 || paramType == 3 || paramType == 4 || paramType == 5 ||
                    paramType == 6 || paramType == 7)
                {
                    if (vsHandle != 0)
                    {
                        const D3DDriver::ShaderConstant *rec;
                        if (FindParameterRecord(*vsRecords, narrowName.c_str(), &rec))
                        {
                            const unsigned int registerIndex = rec->registerIndex;
                            param->vertexRegister = static_cast<unsigned short>(registerIndex);
                            const unsigned int registerCount = rec->registerCount;
                            param->vertexRegisterCount = static_cast<unsigned short>(registerCount);
                            const bool cm = rec->colMajor;
                            param->flag1C = static_cast<unsigned char>(cm);
                            param->flag = paramType == 7 && rec->kind == 0;
                        }
                    }
                    if (psHandle != 0)
                    {
                        const D3DDriver::ShaderConstant *rec;
                        if (FindParameterRecord(*psRecords, narrowName.c_str(), &rec))
                        {
                            const unsigned int registerIndex = rec->registerIndex;
                            param->pixelRegister = static_cast<unsigned short>(registerIndex);
                            const unsigned int registerCount = rec->registerCount;
                            param->pixelRegisterCount = static_cast<unsigned short>(registerCount);
                            const bool cm = rec->colMajor;
                            param->flag1C = static_cast<unsigned char>(cm);
                            param->flag = paramType == 7 && rec->kind == 0;
                        }
                    }
                }
                if (vsHandle == 0 && psHandle == 0)
                {
                    unused = true;
                }
            }
            if (unused)
            {
                list->RemoveValue(param);
                --j;
            }
        }
    }

    fieldB8.Clear(false);
    fieldC8.Clear(false);
    for (unsigned int listIndex = 0; listIndex < 2; ++listIndex)
    {
        ECBase::ECDynArray<MaterialParam *> *list = (listIndex == 0) ? &field78 : &field88;
        unsigned int count = list->InlineSize();
        for (unsigned int j = 0; j < count; ++j)
        {
            MaterialParam *param = (*list)[j];
            int paramType = param->GetType();
            if (paramType == 0 || (paramType > 6 && paramType <= 8))
            {
                fieldB8.push_back(param);
            }
            else
            {
                fieldC8.push_back(param);
            }
        }
    }

    parameterRequests.Clear(false);
    fieldA8.Clear(false);

    for (unsigned int i = 0; i < artParameters.InlineSize(); ++i)
    {
        MaterialArtParameter *artParam = artParameters[i];
        int artType = artParam->GetType();
        MaterialParam *created = 0;
        unsigned int vsHandle = 0;
        unsigned int psHandle = 0;

        if (artType == 0)
        {
            MaterialArtTexture *texParam = static_cast<MaterialArtTexture *>(artParam);
            unsigned int stage = texParam->GetStage();
            ECBase::PoolCharString *samplerName = texParam->GetSamplerName();
            if (static_cast<unsigned short>(stage) == 0xFFFF)
            {
                int resolved = driver->vfunction69(GetPixelShaderHandle(), *samplerName);
                stage = static_cast<unsigned short>(resolved);
                if (static_cast<unsigned short>(resolved) == 0xFFFF)
                {
                    continue;
                }
            }
            created = MaterialTextureParam::Create(static_cast<const ECBase::ECString *>(texParam->GetName()),
                                                   samplerName, stage);
        }
        else if (artType == 8)
        {
            MaterialArtEffectTexture *effParam = static_cast<MaterialArtEffectTexture *>(artParam);
            Renderer::FrameBufferEffect *effect = Renderer::FindFrameBufferEffect(&effParam->effectName);
            if (effect == 0)
            {
                continue;
            }
            Renderer::FrameBufferResource *res = effect->FindResource(&effParam->resourceName);
            if (res == 0)
            {
                continue;
            }
            ECBase::PoolCharString *samplerName = effParam->GetSamplerName();
            unsigned int stage = effParam->GetStage();
            if (static_cast<unsigned short>(stage) == 0xFFFF)
            {
                int resolved = driver->vfunction69(GetPixelShaderHandle(), *samplerName);
                stage = static_cast<unsigned short>(resolved);
                if (static_cast<unsigned short>(resolved) == 0xFFFF)
                {
                    continue;
                }
            }
            created =
                static_cast<MaterialParam *>(MaterialTextureParamRef::Create(effParam->GetName(), samplerName, stage));
            Renderer::FBRenderTargetResource *target = 0;
            switch (res->kind)
            {
            case 0:
                target = static_cast<Renderer::FBRenderTargetResource *>(res);
                break;
            case 1: {
                int sizeClass = static_cast<Renderer::FBBackbufferResource *>(res)->sizeClass;
                target = static_cast<Renderer::FBRenderTargetResource *>(Renderer::GetPreallocatedResource(sizeClass));
                break;
            }
            }
            static_cast<MaterialTextureParamRef *>(created)->valueReference = &target->textureHandle;
            created->SetValue(created->GetValueReference(), sizeof(target->textureHandle), 0);
            created->usage = 0x14;
        }
        else
        {
            ECBase::PoolCharString narrowName = static_cast<ECBase::ECString *>(artParam->GetName())->ToNarrow();
            vsHandle = driver->vfunction70(vertexShader.Get()->GetDeviceShader(), narrowName);
            psHandle = driver->vfunction70(pixelShader.Get()->GetDeviceShader(), narrowName);
            if (vsHandle != 0 || psHandle != 0)
            {
                switch (artType)
                {
                case 1:
                    created = TemplateShaderParam<float>::Create(artParam->GetName());
                    break;
                case 5:
                    created = TemplateShaderParam<Math::Matrix4x4f>::Create(artParam->GetName());
                    break;
                case 2:
                    created = TemplateShaderParam<Math::Vector4f>::Create(artParam->GetName());
                    break;
                case 4:
                    TemplateShaderParam<Math::Color4f>::Create(artParam->GetName());
                    // The color path falls through to the vector-array factory.
                case 3:
                    created = static_cast<MaterialParam *>(MaterialParamVector4ArrayRef::Create(artParam->GetName()));
                    break;
                }
            }
        }

        if (created != 0)
        {
            ECBase::PoolCharString narrowName = static_cast<ECBase::ECString *>(created->GetName())->ToNarrow();
            created->vertexShaderHandle = vsHandle;
            if (vsHandle != 0)
            {
                const D3DDriver::ShaderConstant *rec;
                if (FindParameterRecord(*vsRecords, narrowName.c_str(), &rec))
                {
                    const unsigned int index = rec->registerIndex;
                    created->vertexRegister = static_cast<unsigned short>(index);
                    const unsigned int count = rec->registerCount;
                    created->vertexRegisterCount = static_cast<unsigned short>(count);
                    const bool cm = rec->colMajor;
                    created->flag1C = static_cast<unsigned char>(cm);
                }
            }
            created->pixelShaderHandle = psHandle;
            if (psHandle != 0)
            {
                const D3DDriver::ShaderConstant *rec;
                if (FindParameterRecord(*psRecords, narrowName.c_str(), &rec))
                {
                    const unsigned int index = rec->registerIndex;
                    created->pixelRegister = static_cast<unsigned short>(index);
                    const unsigned int count = rec->registerCount;
                    created->pixelRegisterCount = static_cast<unsigned short>(count);
                    const bool cm = rec->colMajor;
                    created->flag1C = static_cast<unsigned char>(cm);
                }
            }
            parameterRequests.push_back(created);
            if (IsTextureType(artType))
            {
                fieldA8.push_back(created);
            }
        }
    }

    {
        ECBase::ECDynArray<MaterialParam *> allParams(0);
        allParams.append(&parameterRequests);
        allParams.append(&field88);
        allParams.append(&field78);

        registers = 0;
        MaterialPassParameterLess pred;
        pred.stage = true;
        allParams.Sort(pred);
        AssignParameterRegisters(&allParams, &registers, true);
        BuildConstantRanges(&allParams, true);

        pred.stage = false;
        allParams.Sort(pred);
        AssignParameterRegisters(&allParams, &registers, false);
        BuildConstantRanges(&allParams, false);
    }
}

// FUNCTION: 0x00505C10
unsigned int __cdecl Graphics::MaterialPass::AllocParameterBytes(unsigned int bytes)
{
    static unsigned int s_parameterPoolSize = 0x200000;
    if (s_parameterPoolBlock == 0)
    {
        s_parameterPoolBlock = new char[s_parameterPoolSize];
        s_parameterPoolUsed = 0;
    }
    unsigned int total = s_parameterPoolUsed + bytes;
    if (total >= s_parameterPoolSize)
    {
        unsigned int newSize =
            s_parameterPoolSize + ((s_parameterPoolSize >> 1) > bytes ? (s_parameterPoolSize >> 1) : bytes);
        s_parameterPoolFullBlocks.push_back(s_parameterPoolBlock);
        s_parameterPoolBlock = new char[newSize];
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
            char **p = s_parameterPoolFullBlocks.GetOrDefault(i);
            operator delete(*p);
        }
        s_parameterPoolFullBlocks.Clear(false);
    }
}

// FUNCTION: 0x00505D40
bool Graphics::MaterialEffectPass::LoadFrameBufferEffect(const ECBase::ECString &effectName)
{
    Renderer::FrameBufferEffects local(1);
    if (local.LoadAndAdd(const_cast<ECBase::ECString *>(&effectName), true) >= 1)
    {
        Renderer::FrameBufferEffect *found = local.Find(const_cast<ECBase::ECString *>(&effectName));
        if (found != 0)
        {
            Renderer::FrameBufferEffect *value = found;
            local.effects.RemoveValue(value);
            if (effect != 0)
            {
                delete effect;
                stages.Clear(false);
            }
            effect = found;
            found->BroadcastEvent(0);
            unsigned int count = effect->GetStageCount();
            stages.ReserveIfAboveSize(count);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00505E50
bool Graphics::MaterialEffectPass::AddAllStages()
{
    if (effect != 0)
    {
        stages.Clear(false);
        unsigned int count = effect->GetStageCount();
        unsigned int index = 0;
        if (count > 0)
        {
            do
            {
                Renderer::FrameBufferStage *stage = effect->GetStage(index);
                stages.push_back(stage);
                ++index;
            } while (index < count);
        }
        return true;
    }
    return false;
}

static __forceinline int DeviceShaderHandle(void *shader)
{
    return reinterpret_cast<int>(shader);
}

static __forceinline bool IsShaderValid(Graphics::MaterialShader *shader)
{
    return reinterpret_cast<Renderer::FrameBufferResource *>(shader)->IsValid();
}

template <class T>
static __forceinline void AssignShader(Multithreading::SynchSafePointer<T> &dst,
                                       const Multithreading::SynchSafePointer<Graphics::MaterialShader> &src)
{
    reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialShader> &>(dst) = src;
}

// FUNCTION: 0x00505EC0
bool Graphics::MaterialEffectPass::Load()
{
    return valid = AddAllStages();
}

// FUNCTION: 0x00505ED0
void Graphics::MaterialPass::Rebind()
{
    unk4C = DeviceShaderHandle(vertexShader.Get()->GetDeviceShader());
    unk50 = DeviceShaderHandle(pixelShader.Get()->GetDeviceShader());
    ResolveParameters();
}

// FUNCTION: 0x00505F00
void Graphics::MaterialParameterBlock::Allocate(unsigned int registers)
{
    parameterOffset = MaterialPass::AllocParameterBytes(registers << 4);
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
            bool isValid = IsShaderValid(shader.Get());
            if (!isValid)
            {
                valid = isValid;
                return false;
            }
            AssignShader(vertexShader, shader);
            unk4C = DeviceShaderHandle(vertexShader.Get()->GetDeviceShader());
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
            bool isValid = IsShaderValid(shader.Get());
            if (!isValid)
            {
                valid = isValid;
                return false;
            }
            AssignShader(pixelShader, shader);
            unk50 = DeviceShaderHandle(pixelShader.Get()->GetDeviceShader());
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
        Multithreading::SynchSafePointer<Graphics::MaterialState> local =
            s_stateManager->FindOrLoad(const_cast<ECBase::ECString *>(&AsECString(name)));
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

// FUNCTION: 0x005064B0
Graphics::MaterialEffectPass::MaterialEffectPass() : effect(0)
{
    valid = false;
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
bool Graphics::MaterialPass::Apply(void *batch, void *context, int instanceCount, MaterialParameterBlock *block,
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
    device->DrawBatch(static_cast<Graphics::Batch *>(batch), instanceCount, 0xffffffff, 0, 0);
    return true;
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
bool Graphics::MaterialPass::vf1C()
{
    return true;
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialPass::SetName(const void *)
{
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialEffectPass::SetName(const ECBase::ECString &)
{
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
