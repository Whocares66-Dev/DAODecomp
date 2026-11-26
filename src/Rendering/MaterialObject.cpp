#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Math/VectorUA4f.h"

int Graphics::MaterialObject::s_instanceCount;

namespace std {
template<> void vector<Math::Float4>::resize(size_type newSize);
}


// From src/Rendering/0x004FE900_Graphics_MaterialObject_GetResourceContext.cpp
// FUNCTION: 0x004FE900
int Graphics::MaterialObject::GetResourceContext() { return materialId; }

// From src/Rendering/0x004FE910_Graphics_MaterialObject_GetDeclaredTextures.cpp
// FUNCTION: 0x004FE910
ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>* Graphics::MaterialObject::GetDeclaredTextures() { return &declaredTextures; }

// From src/Rendering/0x004FE930_Graphics_MaterialObject_SetOverride.cpp
// FUNCTION: 0x004FE930
void Graphics::MaterialObject::SetOverride(const ECBase::ECString& name) { name38 = name; }

// From src/Rendering/0x004FE940_Graphics_MaterialObject_SetSemantic.cpp
// FUNCTION: 0x004FE940
void Graphics::MaterialObject::SetSemantic(void* sem) { if (sem != 0) semantic = (unsigned int)sem; }

// From src/Rendering/0x004FF370_Graphics_MaterialObject_HasVector4Parameter.cpp
// FUNCTION: 0x004FF370
bool Graphics::MaterialObject::HasVector4Parameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4Defaults.Find(id).valid;
}

// From src/Rendering/0x004FF3B0_Graphics_MaterialObject_HasVector4ArrayParameter.cpp
// FUNCTION: 0x004FF3B0
bool Graphics::MaterialObject::HasVector4ArrayParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4ArrayDefaults.Find(id).valid;
}

// From src/Rendering/0x004FF3F0_Graphics_MaterialObject_HasFloatParameter.cpp
// FUNCTION: 0x004FF3F0
bool Graphics::MaterialObject::HasFloatParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return floatDefaults.TryFind(id).valid;
}

// From src/Rendering/0x004FF430_Graphics_MaterialObject_HasMatrixParameter.cpp
// FUNCTION: 0x004FF430
bool Graphics::MaterialObject::HasMatrixParameter(void* name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return matrixDefaults.TryFind(id).valid;
}

// From src/Rendering/0x00500FD0_Graphics_MaterialObject_SetFloatParameter.cpp
// FUNCTION: 0x00500FD0
void Graphics::MaterialObject::SetFloatParameter(void* name, float value)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    floatDefaults.entries[(unsigned int&)name] = value;
}

// From src/Rendering/0x00501010_Graphics_MaterialObject_SetSoundTypeParameter.cpp
// FUNCTION: 0x00501010
void Graphics::MaterialObject::SetSoundTypeParameter(void* name, unsigned int value)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    soundTypeDefaults.entries[(unsigned int&)name] = value;
}

// From src/Rendering/0x00501A50_Graphics_MaterialObject_ClearParameters.cpp
// FUNCTION: 0x00501A50
void Graphics::MaterialObject::ClearParameters()
{
    {
        Map<unsigned int, void*>::Iterator it;
        matrixDefaults.Begin(it);
        if (it.valid) {
            do {
                delete (Math::Matrix4x4f*)matrixDefaults.Value(it);
                matrixDefaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, Math::Float4>::Iterator it;
        vector4Defaults.Begin(it);
        if (it.valid) {
            do {
                vector4Defaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, float>::Iterator it;
        floatDefaults.Begin(it);
        if (it.valid) {
            do {
                floatDefaults.Next(it);
            } while (it.valid);
        }
    }
    textureDefaults.clear();
    vector4ArrayDefaults.entries.clear();
    vector4Defaults.entries.clear();
    floatDefaults.entries.clear();
    soundTypeDefaults.entries.clear();
    matrixDefaults.entries.clear();
    declaredTextures.Clear(false);
}

// From src/Rendering/0x00502220_Graphics_MaterialObject_MaterialObject.cpp
// FUNCTION: 0x00502220
Graphics::MaterialObject::MaterialObject(void* resource_context)
 : handle(0), field14(0), field18(-1), textureDefaults(0),
 vector4ArrayDefaults(ECBase::ECDynArray<Math::Float4>(0)), vector4Defaults(Math::Float4()), declaredTextures(0)
{
 materialId = (unsigned)resource_context;
 handle = (int*)0;
 field10 = 1;
 serial = s_nextId;
 ++s_nextId;
 ++s_instanceCount;
}

// From src/Rendering/0x00502430_Graphics_MaterialObject_MaterialObject.cpp
// FUNCTION: 0x00502430
Graphics::MaterialObject::~MaterialObject()
{
    ClearParameters();
    --s_instanceCount;
}

// From src/Rendering/0x00502770_Graphics_MaterialObject_SetVector4ArrayParameter.cpp
// FUNCTION: 0x00502770
void Graphics::MaterialObject::SetVector4ArrayParameter(void* name, void* array)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    vector4ArrayDefaults.entries[(unsigned int&)name] = *(ECBase::ECDynArray<Math::Float4>*)array;
}

// From src/Rendering/0x005028C0_Graphics_MaterialObject_ApplyParamDefaults.cpp
// FUNCTION: 0x005028C0
bool Graphics::MaterialObject::ApplyParamDefaults(ECBase::ECDynArray<Graphics::MaterialArtParameter*>& params)
{
    bool ok = true;
    for (unsigned int idx = params.size(); idx != 0; ) {
        MaterialArtParameter* param = params[--idx];
        void* name = param->GetName();
        if (param->GetType() == 0) {
            if (!HasTextureParameter(name) && param->IsDefault()) {
                SetTextureParameterByName(name, static_cast<MaterialArtTexture*>(param)->GetDefaultName());
            }
        } else if (param->GetType() == 1) {
            if (!HasFloatParameter(name)) {
                if (param->IsDefault()) {
                    const float* value = static_cast<const float*>(static_cast<MaterialArtFloat*>(param)->GetValuePointer());
                    SetFloatParameter(name, *value);
                } else {
                    SetFloatParameter(name, 0.0f);
                }
            }
        } else if (param->GetType() == 2) {
            if (!HasVector4Parameter(name)) {
                if (param->IsDefault()) {
                    ECBase::ECDynArray<Math::Float4>* values =
                        static_cast<ECBase::ECDynArray<Math::Float4>*>(static_cast<MaterialArtVector4f*>(param)->GetValuePointer());
                    if (values->Count() == 1)
                        SetVector4Parameter(name, *static_cast<const Math::Float4*>(values->At(0)));
                    else
                        SetVector4Parameter(name, Math::Float4(0, 0, 0, 0));
                } else {
                    SetVector4Parameter(name, Math::Float4(0, 0, 0, 0));
                }
            }
        } else if (param->GetType() == 3) {
            if (!HasVector4ArrayParameter(name)) {
                if (param->IsDefault()) {
                    MaterialArtVector4f* vectorParam = static_cast<MaterialArtVector4f*>(param);
                    ECBase::ECDynArray<Math::Float4>* values =
                        static_cast<ECBase::ECDynArray<Math::Float4>*>(vectorParam->GetValuePointer());
                    if (values->size() >= vectorParam->count) {
                        values->resize(vectorParam->count);
                        SetVector4ArrayParameter(name, values);
                    } else {
                        ECBase::ECDynArray<Math::Float4> defaults(0);
                        unsigned int count = vectorParam->count;
                        defaults.resize(count);
                        SetVector4ArrayParameter(name, &defaults);
                    }
                } else {
                    ok = false;
                }
            }
        } else if (param->GetType() == 5 && !HasMatrixParameter(name)) {
            void* matrix;
            if (param->IsDefault())
                matrix = static_cast<MaterialArtMatrix4x4f*>(param)->GetValuePointer();
            else
                matrix = Math::Matrix4x4f::GetIdentity();
            SetMatrixParameter(name, matrix);
        }
    }
    return ok;
}
