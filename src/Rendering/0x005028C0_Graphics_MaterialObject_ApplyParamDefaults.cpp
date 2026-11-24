#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Math/VectorUA4f.h"

// Out of line in the exe (0x0046C420): the vector parameter's values are resized by call.
namespace std { template<> void vector<Math::Float4>::resize(size_type newSize); }


namespace Graphics {
class MaterialObject {
public:
    bool HasTextureParameter(void* name);
    bool HasFloatParameter(void* name);
    bool HasVector4Parameter(void* name);
    bool HasVector4ArrayParameter(void* name);
    bool HasMatrixParameter(void* name);
    void SetFloatParameter(void* name, float value);
    void SetMatrixParameter(void* name, void* matrix);
    void SetVector4Parameter(void* name, const Math::VectorUA4f& vector);
    void SetVector4ArrayParameter(void* name, void* array);
    void SetTextureParameterByName(void* name, void* resourceName);
    bool ApplyParamDefaults(ECBase::ECDynArray<Graphics::MaterialArtParameter*>& params);
};
}


// FUNCTION: 0x005028C0
bool Graphics::MaterialObject::ApplyParamDefaults(ECBase::ECDynArray<Graphics::MaterialArtParameter*>& params)
{
    bool ok = true;
    for (unsigned int idx = params.size(); idx != 0; ) {
        MaterialArtParameter* param = params[--idx];
        void* name = param->GetName();
        if (param->GetType() == 0) {
            if (!HasTextureParameter(name) && param->HasDefault()) {
                SetTextureParameterByName(name, static_cast<MaterialArtTexture*>(param)->GetDefaultName());
            }
        } else if (param->GetType() == 1) {
            if (!HasFloatParameter(name)) {
                if (param->HasDefault()) {
                    const float* value = static_cast<const float*>(static_cast<MaterialArtFloat*>(param)->GetValuePointer());
                    SetFloatParameter(name, *value);
                } else {
                    SetFloatParameter(name, 0.0f);
                }
            }
        } else if (param->GetType() == 2) {
            if (!HasVector4Parameter(name)) {
                if (param->HasDefault()) {
                    ECBase::ECDynArray<Math::Float4>* values =
                        static_cast<ECBase::ECDynArray<Math::Float4>*>(static_cast<MaterialArtVector4f*>(param)->GetValuePointer());
                    if (values->Count() == 1)
                        SetVector4Parameter(name, *static_cast<const Math::VectorUA4f*>(values->At(0)));
                    else
                        SetVector4Parameter(name, Math::VectorUA4f(0, 0, 0, 0));
                } else {
                    SetVector4Parameter(name, Math::VectorUA4f(0, 0, 0, 0));
                }
            }
        } else if (param->GetType() == 3) {
            if (!HasVector4ArrayParameter(name)) {
                if (param->HasDefault()) {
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
            if (param->HasDefault())
                matrix = static_cast<MaterialArtMatrix4x4f*>(param)->GetValuePointer();
            else
                matrix = Math::Matrix4x4f::GetIdentity();
            SetMatrixParameter(name, matrix);
        }
    }
    return ok;
}
