// The original translation unit of the object 0x004F93A0..0x004FBB30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialState.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DPixelShader.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/DeviceState.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialStateEntry.h"
#include "Graphics/MaterialStateManager.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include <cstring>
#include <vector>

extern template class Multithreading::SynchSafePointer<Graphics::MaterialPixelShader>;
extern template class Multithreading::SynchSafePointer<Graphics::MaterialState>;

// The accessors below survive ICF in other objects' ranges (0x00423DF0, 0x00844A80, 0x00424060).
// FUNCTION: 0x00423DF0
ECBase::ECDynArray<Graphics::MaterialSamplerState> &Graphics::MaterialState::GetSamplerStates()
{
    return samplerStates;
}

// folded in the exe with Console::ConsoleString::GetColor (0x00844A80)
ECBase::ECDynArray<Graphics::DeviceStatePair> &Graphics::MaterialState::GetDeviceStates()
{
    return deviceStates;
}

// folded in the exe with Stub::GetDword_0x4C (0x00424060)
unsigned int Graphics::MaterialState::GetSerial()
{
    return serial;
}

// FUNCTION: 0x004F93A0
bool Graphics::MaterialState::IsValid()
{
    return valid;
}

// From src/Rendering/0x004F93B0_Graphics_ParseDeviceStateName.cpp
// FUNCTION: 0x004F93B0
int Graphics::MaterialState::ParseDeviceStateName(const ECBase::ECString &name)
{
    if (name == L"DS_ZENABLE")
        return DS_ZENABLE;
    if (name == L"DS_FILLMODE")
        return DS_FILLMODE;
    if (name == L"DS_SHADEMODE")
        return DS_SHADEMODE;
    if (name == L"DS_ZWRITEENABLE")
        return DS_ZWRITEENABLE;
    if (name == L"DS_ALPHATESTENABLE")
        return DS_ALPHATESTENABLE;
    if (name == L"DS_SRCBLEND")
        return DS_SRCBLEND;
    if (name == L"DS_DESTBLEND")
        return DS_DESTBLEND;
    if (name == L"DS_CULLMODE")
        return DS_CULLMODE;
    if (name == L"DS_ZFUNC")
        return DS_ZFUNC;
    if (name == L"DS_ALPHAREF")
        return DS_ALPHAREF;
    if (name == L"DS_ALPHAFUNC")
        return DS_ALPHAFUNC;
    if (name == L"DS_ALPHABLENDENABLE")
        return DS_ALPHABLENDENABLE;
    if (name == L"DS_FOGENABLE")
        return DS_FOGENABLE;
    if (name == L"DS_FOGCOLOR")
        return DS_FOGCOLOR;
    if (name == L"DS_FOGTABLEMODE")
        return DS_FOGTABLEMODE;
    if (name == L"DS_FOGSTART")
        return DS_FOGSTART;
    if (name == L"DS_FOGEND")
        return DS_FOGEND;
    if (name == L"DS_FOGDENSITY")
        return DS_FOGDENSITY;
    if (name == L"DS_RANGEFOGENABLE")
        return DS_RANGEFOGENABLE;
    if (name == L"DS_STENCILENABLE")
        return DS_STENCILENABLE;
    if (name == L"DS_STENCILFAIL")
        return DS_STENCILFAIL;
    if (name == L"DS_STENCILZFAIL")
        return DS_STENCILZFAIL;
    if (name == L"DS_STENCILPASS")
        return DS_STENCILPASS;
    if (name == L"DS_STENCILFUNC")
        return DS_STENCILFUNC;
    if (name == L"DS_STENCILREF")
        return DS_STENCILREF;
    if (name == L"DS_STENCILMASK")
        return DS_STENCILMASK;
    if (name == L"DS_STENCILWRITEMASK")
        return DS_STENCILWRITEMASK;
    if (name == L"DS_CLIPPING")
        return DS_CLIPPING;
    if (name == L"DS_FOGVERTEXMODE")
        return DS_FOGVERTEXMODE;
    if (name == L"DS_CLIPPLANEENABLE")
        return DS_CLIPPLANEENABLE;
    if (name == L"DS_MULTISAMPLEANTIALIAS")
        return DS_MULTISAMPLEANTIALIAS;
    if (name == L"DS_MULTISAMPLEMASK")
        return DS_MULTISAMPLEMASK;
    if (name == L"DS_COLORWRITEMASK")
        return DS_COLORWRITEMASK;
    if (name == L"DS_BLENDOP")
        return DS_BLENDOP;
    if (name == L"DS_SCISSORTESTENABLE")
        return DS_SCISSORTESTENABLE;
    if (name == L"DS_SLOPESCALEDEPTHBIAS")
        return DS_SLOPESCALEDEPTHBIAS;
    if (name == L"DS_TWOSIDEDSTENCILMODE")
        return DS_TWOSIDEDSTENCILMODE;
    if (name == L"DS_CCW_STENCILFAIL")
        return DS_CCW_STENCILFAIL;
    if (name == L"DS_CCW_STENCILZFAIL")
        return DS_CCW_STENCILZFAIL;
    if (name == L"DS_CCW_STENCILPASS")
        return DS_CCW_STENCILPASS;
    if (name == L"DS_CCW_STENCILFUNC")
        return DS_CCW_STENCILFUNC;
    if (name == L"DS_COLORWRITEMASK1")
        return DS_COLORWRITEMASK1;
    if (name == L"DS_COLORWRITEMASK2")
        return DS_COLORWRITEMASK2;
    if (name == L"DS_COLORWRITEMASK3")
        return DS_COLORWRITEMASK3;
    if (name == L"DS_BLENDFACTOR")
        return DS_BLENDFACTOR;
    if (name == L"DS_SRGBWRITEENABLE")
        return DS_SRGBWRITEENABLE;
    if (name == L"DS_DEPTHBIAS")
        return DS_DEPTHBIAS;
    if (name == L"DS_SEPARATEALPHABLENDENABLE")
        return DS_SEPARATEALPHABLENDENABLE;
    if (name == L"DS_SRCBLENDALPHA")
        return DS_SRCBLENDALPHA;
    if (name == L"DS_DESTBLENDALPHA")
        return DS_DESTBLENDALPHA;
    return (name == L"DS_BLENDOPALPHA") ? DS_BLENDOPALPHA : -1;
}

// From src/Rendering/0x004F98B0_Graphics_ParseDeviceStateValue.cpp
// FUNCTION: 0x004F98B0
unsigned int Graphics::MaterialState::ParseDeviceStateValue(const ECBase::ECString &value)
{
    if (value == L"ZBUFFERENABLE_FALSE")
        return ZBUFFERENABLE_FALSE;
    if (value == L"ZBUFFERENABLE_TRUE")
        return ZBUFFERENABLE_TRUE;
    if (value == L"ZBUFFER_USEW")
        return ZBUFFER_USEW;
    if (value == L"FILL_POINT")
        return FILL_POINT;
    if (value == L"FILL_WIREFRAME")
        return FILL_WIREFRAME;
    if (value == L"FILL_SOLID")
        return FILL_SOLID;
    if (value == L"SHADE_FLAT")
        return SHADE_FLAT;
    if (value == L"SHADE_GOURAUD")
        return SHADE_GOURAUD;
    if (value == L"BLEND_ZERO")
        return BLEND_ZERO;
    if (value == L"BLEND_ONE")
        return BLEND_ONE;
    if (value == L"BLEND_SRCCOLOR")
        return BLEND_SRCCOLOR;
    if (value == L"BLEND_INVSRCCOLOR")
        return BLEND_INVSRCCOLOR;
    if (value == L"BLEND_SRCALPHA")
        return BLEND_SRCALPHA;
    if (value == L"BLEND_INVSRCALPHA")
        return BLEND_INVSRCALPHA;
    if (value == L"BLEND_DESTALPHA")
        return BLEND_DESTALPHA;
    if (value == L"BLEND_INVDESTALPHA")
        return BLEND_INVDESTALPHA;
    if (value == L"BLEND_DESTCOLOR")
        return BLEND_DESTCOLOR;
    if (value == L"BLEND_INVDESTCOLOR")
        return BLEND_INVDESTCOLOR;
    if (value == L"BLEND_SRCALPHASAT")
        return BLEND_SRCALPHASAT;
    if (value == L"BLEND_BLENDFACTOR")
        return BLEND_BLENDFACTOR;
    if (value == L"BLEND_INVBLENDFACTOR")
        return BLEND_INVBLENDFACTOR;
    if (value == L"CULL_NONE")
        return CULL_NONE;
    if (value == L"CULL_CW")
        return CULL_CW;
    if (value == L"CULL_CCW")
        return CULL_CCW;
    if (value == L"CMP_NEVER")
        return CMP_NEVER;
    if (value == L"CMP_LESS")
        return CMP_LESS;
    if (value == L"CMP_EQUAL")
        return CMP_EQUAL;
    if (value == L"CMP_LESSEQUAL")
        return CMP_LESSEQUAL;
    if (value == L"CMP_GREATER")
        return CMP_GREATER;
    if (value == L"CMP_NOTEQUAL")
        return CMP_NOTEQUAL;
    if (value == L"CMP_GREATEREQUAL")
        return CMP_GREATEREQUAL;
    if (value == L"CMP_ALWAYS")
        return CMP_ALWAYS;
    if (value == L"FOG_NONE")
        return FOG_NONE;
    if (value == L"FOG_EXP")
        return FOG_EXP;
    if (value == L"FOG_EXP2")
        return FOG_EXP2;
    if (value == L"FOG_LINEAR")
        return FOG_LINEAR;
    if (value == L"STENCILOP_KEEP")
        return STENCILOP_KEEP;
    if (value == L"STENCILOP_ZERO")
        return STENCILOP_ZERO;
    if (value == L"STENCILOP_REPLACE")
        return STENCILOP_REPLACE;
    if (value == L"STENCILOP_INCRSAT")
        return STENCILOP_INCRSAT;
    if (value == L"STENCILOP_DECRSAT")
        return STENCILOP_DECRSAT;
    if (value == L"STENCILOP_INVERT")
        return STENCILOP_INVERT;
    if (value == L"STENCILOP_INCR")
        return STENCILOP_INCR;
    if (value == L"STENCILOP_DECR")
        return STENCILOP_DECR;
    if (value == L"BLENDOP_ADD")
        return BLENDOP_ADD;
    if (value == L"BLENDOP_SUBTRACT")
        return BLENDOP_SUBTRACT;
    if (value == L"BLENDOP_REVSUBTRACT")
        return BLENDOP_REVSUBTRACT;
    if (value == L"BLENDOP_MIN")
        return BLENDOP_MIN;
    if (value == L"BLENDOP_MAX")
        return BLENDOP_MAX;
    if (value == L"TRUE")
        return 1;
    if (value == L"FALSE")
        return 0;
    int result = value.WideToLong();
    if (result == 0)
    {
        float f = value.WideToFloat();
        if (f != 0.0f)
        {
            unsigned int bits;
            std::memcpy(&bits, &f, sizeof(bits));
            return bits;
        }
    }
    return result;
}

// From src/Rendering/0x004F9DE0_Graphics_ParseSamplerStateName.cpp
// FUNCTION: 0x004F9DE0
int Graphics::MaterialState::ParseSamplerStateName(const ECBase::ECString &name)
{
    if (name == L"SAMP_ADDRESSU")
        return SAMP_ADDRESSU;
    if (name == L"SAMP_ADDRESSV")
        return SAMP_ADDRESSV;
    if (name == L"SAMP_ADDRESSW")
        return SAMP_ADDRESSW;
    if (name == L"SAMP_MAGFILTER")
        return SAMP_MAGFILTER;
    if (name == L"SAMP_MINFILTER")
        return SAMP_MINFILTER;
    if (name == L"SAMP_MIPFILTER")
        return SAMP_MIPFILTER;
    if (name == L"SAMP_MIPMAPLODBIAS")
        return SAMP_MIPMAPLODBIAS;
    if (name == L"SAMP_MAXMIPLEVEL")
        return SAMP_MAXMIPLEVEL;
    if (!(name == L"SAMP_MAXANISOTROPY"))
    {
        if (name == L"SAMP_SRGBTEXTURE")
            return SAMP_SRGBTEXTURE;
        if (name == L"SAMP_ELEMENTINDEX")
            return SAMP_ELEMENTINDEX;
        if (name == L"SAMP_BORDERCOLOR")
            return SAMP_BORDERCOLOR;
    }
    return -1;
}

// From src/Rendering/0x004F9F10_Graphics_ParseSamplerStateValue.cpp
// FUNCTION: 0x004F9F10
unsigned int Graphics::MaterialState::ParseSamplerStateValue(const ECBase::ECString &value)
{
    if (value == L"TEXADD_WRAP")
        return TEXADD_WRAP;
    if (value == L"TEXADD_MIRROR")
        return TEXADD_MIRROR;
    if (value == L"TEXADD_CLAMP")
        return TEXADD_CLAMP;
    if (value == L"TEXADD_BORDER")
        return TEXADD_BORDER;
    if (value == L"TEXADD_MIRRORONCE")
        return TEXADD_MIRRORONCE;
    if (value == L"TEXFILT_NONE")
        return TEXFILT_NONE;
    if (value == L"TEXFILT_POINT")
        return TEXFILT_POINT;
    if (value == L"TEXFILT_LINEAR")
        return TEXFILT_LINEAR;
    if (value == L"TEXFILT_ANISOTROPIC")
        return TEXFILT_ANISOTROPIC;
    if (value == L"TEXFILT_PYRAMIDALQUAD")
        return TEXFILT_PYRAMIDALQUAD;
    if (value == L"TEXFILT_GAUSSIANQUAD")
        return TEXFILT_GAUSSIANQUAD;
    int result = value.WideToLong();
    if (result == 0)
    {
        float f = value.WideToFloat();
        if (f != 0.0f)
        {
            unsigned int bits;
            std::memcpy(&bits, &f, sizeof(bits));
            return bits;
        }
    }
    return result;
}

// FUNCTION: 0x004FA060 std::vector<Graphics::MaterialStateEntry>::size
template std::vector<Graphics::MaterialStateEntry>::size_type std::vector<Graphics::MaterialStateEntry>::size() const;

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();

// From src/Rendering/0x004FA100_Graphics_MaterialState_GetMemoryFootprint.cpp
// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int *main, int *other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + 0x9c;
    *main = *main + name.size() * 2;
    int dc = deviceStates.size();
    int sc = samplerStates.size();
    *main = *main + dc * 8 + sc * 0x44;
}

// FUNCTION: 0x004FA180 ECBase::ECDynArray<Multithreading::SynchSafePointer<void>* >::Back

// From
// src/Core/0x004FA1E0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA1E0
Multithreading::SynchSafePointerListBase::~SynchSafePointerListBase()
{
}

// From
// src/Core/0x004FA240_Multithreading_SynchSafePointerListBase_IsUnreferenced.cpp
// FUNCTION: 0x004FA240
inline bool Multithreading::SynchSafePointerListBase::IsUnreferenced() const
{
    if (strongCount == 0)
        return true;
    return false;
}

static inline Graphics::MaterialStateMap &AssignSamplerIndices(Graphics::MaterialStateMap &dest,
                                                               const Graphics::MaterialStateMap &source)
{
    if (&dest != &source)
    {
        dest.values = source.values;
        dest.defaultKey = source.defaultKey;
        dest.defaultValue = source.defaultValue;
    }
    return dest;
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

// FUNCTION: 0x004FA350
Graphics::MaterialStateEntry &Graphics::MaterialStateEntry::operator=(const MaterialStateEntry &other)
{
    samplerStage = other.samplerStage;
    samplerState = other.samplerState;
    samplerStateValue = other.samplerStateValue;
    useSamplerName = other.useSamplerName;
    samplerIndex = other.samplerIndex;
    AssignSamplerIndices(samplerIndicesByShader, other.samplerIndicesByShader);
    samplerName = other.samplerName;
    return *this;
}

// From
// src/Core/0x004FA3D0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA3D0
Multithreading::SynchSafePointerListBase::SynchSafePointerListBase() : holders(0), mutex(true, 0)
{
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
void Graphics::MaterialState::AddDeviceStatePair(const DeviceStatePair *pair)
{
    deviceStates.push_back(*pair);
}

// FUNCTION: 0x004FA490
void Graphics::MaterialState::CreateDeviceStates(Multithreading::SynchSafePointer<MaterialPixelShader> *material)
{
    driver = GetCurrentDriver();
    Multithreading::SynchSafePointer<MaterialPixelShader> &shaderRef = *material;
    PixelShader *deviceShader = shaderRef.Get()->GetDeviceShader();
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
                index = driver->vfunction69(deviceShader, entry.samplerName);
            }
            entry.samplerIndex = entry.samplerIndicesByShader.values[serial];
            unsigned short samplerIndex = static_cast<unsigned short>(entry.samplerIndex);
            if (samplerIndex != 0xffff)
                mask |= 1u << samplerIndex;
        }
        else
        {
            mask |= 1u << entry.samplerStage;
        }
    }
    samplerMask = static_cast<unsigned short>(mask);
}

// FUNCTION: 0x004FA600 Multithreading::SynchSafePointerList<Graphics::MaterialState>::SynchSafePointerList

// FUNCTION: 0x004FA650 Graphics::MaterialStateEntry::MaterialStateEntry

// FUNCTION: 0x004FA7A0 Multithreading::SynchSafePointerList<Graphics::MaterialState>::~SynchSafePointerList

// FUNCTION: 0x004FA860 Graphics::MaterialStateEntry::~MaterialStateEntry

// From src/Rendering/0x004FA8C0_Graphics_MaterialState_SetMaterialObject.cpp
// FUNCTION: 0x004FA8C0
bool Graphics::MaterialState::SetMaterialObject(Multithreading::SynchSafePointer<MaterialPixelShader> *candidate)
{
    driver = GetCurrentDriver();
    if (driver == 0 || !candidate->IsValid())
    {
        return false;
    }
    if (!shader.IsValid() || shader.Get()->GetSerial() != candidate->Get()->GetSerial())
    {
        shader = *candidate;
        shader.MakeWeak();
        CreateDeviceStates(candidate);
    }
    static MaterialStateManager *s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&self);
    return true;
}

// FUNCTION: 0x004FB420 std::vector<Graphics::MaterialStateEntry>::resize(unsigned int)

// FUNCTION: 0x004FB520
template <>
inline __declspec(noinline) ECBase::ECDynArray<Graphics::MaterialSamplerState>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

// FUNCTION: 0x004F9390
ECBase::ECString *Graphics::MaterialState::GetName()
{
    return &name;
}

// From src/Rendering/0x004FB6B0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(GraphicsDriver *device)
{
    shader = 0;
    driver = device;
    valid = true;
    serial = s_nextId;
    s_nextId++;
    self = this;
    samplerMask = 0;
}

unsigned int Graphics::MaterialState::s_nextId;

// folded in the exe with Graphics::MaterialBuilderTemp::SetName (0x0050C500)
void Graphics::MaterialState::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialState::Finalize()
{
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

// FUNCTION: 0x004FBA20
void Graphics::MaterialState::Clone(Multithreading::SynchSafePointer<MaterialState> *into)
{
    Multithreading::SynchSafePointer<MaterialState> &copy = *into;
    GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    copy = new MaterialState(driver);
    copy.Get()->SetName(name);
    copy.Get()->deviceStates = deviceStates;
    copy.Get()->samplerStates = samplerStates;
    copy.Get()->self.MakeWeak();
}

// FUNCTION: 0x00ACF060 `dynamic initializer for 'ECBase::ECDynArray<Graphics::MaterialStateEntry>::s_default''
// FUNCTION: 0x00AD5A10 `dynamic atexit destructor for 'ECBase::ECDynArray<Graphics::MaterialStateEntry>::s_default''
