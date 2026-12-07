// The original translation unit of the object 0x0050F420..0x0050F670 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The material art parameters' source file, 0x0050F070..0x0050F670:
// MaterialArtParameter and its Texture, Float, Vector4f and Matrix4x4f
// subclasses, compiled as one unit (their functions are interleaved by kind in
// the exe, and the subclass constructors keep `this` in edx across the call to
// MaterialArtParameter's constructor 0x0050F250, whose body is visible to
// them). WideStringStream::ResetWideStringStream 0x0050F440 sits in this range
// too: an out-of-line copy of the header's member, emitted beside its first
// caller (set aside for the link).
#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Graphics/MaterialParameterNames.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"
namespace ECBase { template <class T> class ECDynArray; }
namespace Math { class VectorUA4f; }
// 0x004C09D0 (the library's String::WideToFloat): the text's float value.

// FUNCTION: 0x0050F070
void Graphics::MaterialArtParameter::SetName(ECBase::ECString *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    this->nameId = names->GetOrAddId(name);
}

// FUNCTION: 0x0050F090
ECBase::ECString *Graphics::MaterialArtParameter::GetName()
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->nameId);
}

// FUNCTION: 0x0050F0B0
int Graphics::MaterialArtVector4f::GetType()
{
    return (1 < count) + 2;
}

// FUNCTION: 0x0050F0C0
void Graphics::MaterialArtTexture::SetStage(unsigned short stage)
{
    this->stage = stage;
}

// FUNCTION: 0x0050F0D0
void Graphics::MaterialArtTexture::SetDefault(ECBase::ECString *textureName)
{
    if (this->defaultId == Graphics::MaterialArtTexture::s_invalidId)
    {
        Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
        this->defaultId = names->GetOrAddId(textureName);
        this->flag4 = true;
    }
}

// FUNCTION: 0x0050F100
ECBase::ECString *Graphics::MaterialArtTexture::GetDefaultName()
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->defaultId);
}

// FUNCTION: 0x0050F120
unsigned short Graphics::MaterialArtTexture::GetStage()
{
    return stage;
}

// FUNCTION: 0x0050F130
int Graphics::MaterialArtTexture::HasSameStage(Graphics::MaterialArtTexture *other)
{
    if (this->stage != 0xffff && this->stage == other->stage)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0050F160
void Graphics::MaterialArtTexture::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own += 0x34;
}

// FUNCTION: 0x0050F180
void Graphics::MaterialArtFloat::SetDefault(ECBase::ECString *text)
{
    value = text->WideToFloat();
    flag4 = true;
}

// FUNCTION: 0x0050F1A0
void Graphics::MaterialArtFloat::SetMin(ECBase::ECString *text)
{
    min = text->WideToFloat();
}

// FUNCTION: 0x0050F1C0
void Graphics::MaterialArtFloat::SetMax(ECBase::ECString *text)
{
    max = text->WideToFloat();
}

// FUNCTION: 0x0050F1E0
float Graphics::MaterialArtFloat::GetMax()
{
    return max;
}

// FUNCTION: 0x0050F1F0
void Graphics::MaterialArtFloat::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x1c;
}

// FUNCTION: 0x0050F210
void Graphics::MaterialArtVector4f::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x28;
}

// FUNCTION: 0x0050F230
void Graphics::MaterialArtMatrix4x4f::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own += 0x60;
}

// FUNCTION: 0x0050F250
Graphics::MaterialArtParameter::MaterialArtParameter() : flag4(false), nameId(0), valid(true)
{
}

// FUNCTION: 0x0050F270
Graphics::MaterialArtFloat::MaterialArtFloat()
{
    value = 1.0f;
    min = 0.0f;
    max = 1.0f;
}

// FUNCTION: 0x0050F290
Graphics::MaterialArtMatrix4x4f::MaterialArtMatrix4x4f() : Graphics::MaterialArtParameter()
{
}

// FUNCTION: 0x0050F2A0
bool Graphics::MaterialArtParameter::Validate()
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    if (names->GetName(this->nameId)->empty())
    {
        this->valid = false;
    }
    return this->valid;
}

// FUNCTION: 0x0050F2D0
bool Graphics::MaterialArtMatrix4x4f::Validate()
{
    bool result = MaterialArtParameter::Validate();
    valid = result;
    return result;
}

// FUNCTION: 0x0050F2E0
bool Graphics::MaterialArtFloat::Validate()
{
    valid = MaterialArtParameter::Validate();
    if (!(min <= value) || !(value <= max))
    {
        valid = false;
    }
    return valid;
}

// FUNCTION: 0x0050F320
Graphics::MaterialArtTexture::MaterialArtTexture() : stage(0xffff), defaultId(s_invalidId)
{
}

// FUNCTION: 0x0050F350
Graphics::MaterialArtTexture::~MaterialArtTexture()
{
}

// FUNCTION: 0x0050F3B0
void Graphics::MaterialArtTexture::SetSamplerName(ECBase::ECString *name)
{
    samplerName = name->ToNarrow();
}

// FUNCTION: 0x0050F420
Graphics::MaterialArtVector4f::~MaterialArtVector4f()
{
}

// FUNCTION: 0x0050F440
WideStringStream *WideStringStream::ResetWideStringStream(ECBase::ECString text)
{
    stream.clear();
    std::wostream &os = stream;
    text.WriteTo(os);
    return this;
}

// FUNCTION: 0x0050F4E0
Graphics::MaterialArtVector4f::MaterialArtVector4f() : values(0)
{
    flag24 = false;
}

// FUNCTION: 0x0050F540
void Graphics::MaterialArtVector4f::SetDefault(ECBase::ECString *text)
{
    this->flag4 = true;
    WideStringStream ss;
    this->values.Clear(false);
    if (!text->empty())
    {
        ss.ResetWideStringStream(*text);
        while (ss.AtEnd() != true)
        {
            Math::VectorUA4f v(0.0f, 0.0f, 0.0f, 0.0f);
            ss.stream >> v.x;
            ss.stream >> v.y;
            ss.stream >> v.z;
            ss.stream >> v.w;
            this->values.push_back(v);
        }
    }
}

int Graphics::MaterialArtTexture::s_invalidId = -1;

int Graphics::MaterialArtMatrix4x4f::GetType()
{
    return 5;
}

Graphics::MaterialArtFloat::~MaterialArtFloat()
{
}

Graphics::MaterialArtMatrix4x4f::~MaterialArtMatrix4x4f()
{
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int Graphics::MaterialArtFloat::GetType()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::MaterialArtTexture::GetType()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialArtParameter::SetDefault(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialArtParameter::SetMax(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialArtParameter::SetMin(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialArtParameter::SetSamplerName(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialArtParameter::SetStage(unsigned short)
{
}

// folded in the exe with Stub::GetAddress_0x10 (0x00818630)
float *Graphics::MaterialArtFloat::GetValuePointer()
{
    return &value;
}

// folded in the exe with Stub::GetAddress_0x10 (0x00818630)
float *Graphics::MaterialArtMatrix4x4f::GetValuePointer()
{
    return matrix;
}

// folded in the exe with Stub::GetByte_0xC (0x00838210)
bool Graphics::MaterialArtParameter::IsValid()
{
    return valid;
}

// folded in the exe with G2DA::IsLoaded (0x004ECF60)
bool Graphics::MaterialArtParameter::IsDefault()
{
    return flag4;
}

// folded in the exe with GMatrix2D::GetY (0x00977C30)
float Graphics::MaterialArtFloat::GetMin()
{
    return min;
}

// folded in the exe with Graphics::MaterialArtMatrix4x4f::Validate (0x0050F2D0)
bool Graphics::MaterialArtTexture::Validate()
{
    bool result = MaterialArtParameter::Validate();
    valid = result;
    return result;
}

// folded in the exe with Graphics::MaterialArtMatrix4x4f::Validate (0x0050F2D0)
bool Graphics::MaterialArtVector4f::Validate()
{
    bool result = MaterialArtParameter::Validate();
    valid = result;
    return result;
}

// FUNCTION: 0x0050F670
void Graphics::MaterialArtMatrix4x4f::SetDefault(ECBase::ECString *text)
{
    WideStringStream ss;
    if (!text->empty())
    {
        ss.ResetWideStringStream(*text);
        ss.stream >> matrix[0];
        ss.stream >> matrix[1];
        ss.stream >> matrix[2];
        ss.stream >> matrix[3];
        ss.stream >> matrix[4];
        ss.stream >> matrix[5];
        ss.stream >> matrix[6];
        ss.stream >> matrix[7];
        ss.stream >> matrix[8];
        ss.stream >> matrix[9];
        ss.stream >> matrix[10];
        ss.stream >> matrix[11];
        ss.stream >> matrix[12];
        ss.stream >> matrix[13];
        ss.stream >> matrix[14];
        ss.stream >> matrix[15];
        this->flag4 = true;
    }
}

// `lea eax,[ecx+0x14]; ret`: a tiny body the linker folded far from the art
// parameters' unit (0x0050F070..); the library names this address for the
// vector parameter's slot 9.
// FUNCTION: 0x00920030
ECBase::ECDynArray<Math::VectorUA4f> *Graphics::MaterialArtVector4f::GetValuePointer()
{
    return &values;
}
