#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialArtParameter.h"
// These standalone headers carry independent copies of their base declarations.
#define MaterialArtParameter TextureParameter
#define IMemoryFootprint TextureFootprint
#define wstring TextureWstring
#include "Graphics/MaterialArtTexture.h"
#undef wstring
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter VectorParameter
#define IMemoryFootprint VectorFootprint
#define vector ArtVector
#include "Graphics/MaterialArtVector4f.h"
#undef vector
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter FloatParameter
#define IMemoryFootprint FloatFootprint
#include "Graphics/MaterialArtFloat.h"
#undef IMemoryFootprint
#undef MaterialArtParameter
#define MaterialArtParameter MatrixParameter
#define IMemoryFootprint MatrixFootprint
#include "Graphics/MaterialArtMatrix4x4f.h"
#undef IMemoryFootprint
#undef MaterialArtParameter
extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Math/VectorUA4f.h"
namespace Math {



}

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* At(unsigned int index);
};
}

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& atOrDefault(unsigned int i) {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
    vector(unsigned int count);
    void resize(unsigned int newSize);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

#include "G2DA.h"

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
    bool ApplyParamDefaults(std::vector<Graphics::MaterialArtParameter*>& params);
};
}

// This flag getter shares its machine code with G2DA::IsLoaded.
__forceinline bool HasDefault(Graphics::MaterialArtParameter* param) {
    return reinterpret_cast<G2DA*>(param)->G2DA::IsLoaded();
}

// FUNCTION: 0x005028C0
bool Graphics::MaterialObject::ApplyParamDefaults(std::vector<Graphics::MaterialArtParameter*>& params)
{
    bool ok = true;
    for (unsigned int idx = params.size(); idx != 0; ) {
        MaterialArtParameter* param = params.atOrDefault(--idx);
        void* name = param->GetName();
        if (reinterpret_cast<TextureParameter*>(param)->GetType() == 0) {
            if (!HasTextureParameter(name) && HasDefault(param)) {
                SetTextureParameterByName(name, reinterpret_cast<MaterialArtTexture*>(param)->GetDefaultName());
            }
        } else if (reinterpret_cast<TextureParameter*>(param)->GetType() == 1) {
            if (!HasFloatParameter(name)) {
                if (HasDefault(param)) {
                    const float* value = reinterpret_cast<const float* (__thiscall*)(MaterialArtFloat*)>((*reinterpret_cast<void***>(param))[11])(reinterpret_cast<MaterialArtFloat*>(param));
                    SetFloatParameter(name, *value);
                } else {
                    SetFloatParameter(name, 0.0f);
                }
            }
        } else if (reinterpret_cast<TextureParameter*>(param)->GetType() == 2) {
            if (!HasVector4Parameter(name)) {
                if (HasDefault(param)) {
                    ECBase::ECDynArray<Math::VectorUA4f>* values =
                        reinterpret_cast<ECBase::ECDynArray<Math::VectorUA4f>*>(reinterpret_cast<MaterialArtVector4f*>(param)->GetValuePointer());
                    unsigned int count = values->first == 0 ? 0 : (unsigned int)(values->last - values->first);
                    if (count == 1)
                        SetVector4Parameter(name, *values->At(0));
                    else
                        SetVector4Parameter(name, Math::VectorUA4f(0, 0, 0, 0));
                } else {
                    SetVector4Parameter(name, Math::VectorUA4f(0, 0, 0, 0));
                }
            }
        } else if (reinterpret_cast<TextureParameter*>(param)->GetType() == 3) {
            if (!HasVector4ArrayParameter(name)) {
                if (HasDefault(param)) {
                    MaterialArtVector4f* vectorParam = reinterpret_cast<MaterialArtVector4f*>(param);
                    std::vector<Math::Vector4f>* values =
                        reinterpret_cast<std::vector<Math::Vector4f>*>(vectorParam->GetValuePointer());
                    if (values->size() >= vectorParam->unk10) {
                        values->resize(vectorParam->unk10);
                        SetVector4ArrayParameter(name, values);
                    } else {
                        std::vector<Math::Vector4f> defaults(0);
                        unsigned int count = vectorParam->unk10;
                        defaults.resize(count);
                        SetVector4ArrayParameter(name, &defaults);
                    }
                } else {
                    ok = false;
                }
            }
        } else if (reinterpret_cast<TextureParameter*>(param)->GetType() == 5 && !HasMatrixParameter(name)) {
            void* matrix;
            if (HasDefault(param))
                matrix = reinterpret_cast<Math::Matrix4x4f* (__thiscall*)(MaterialArtMatrix4x4f*)>((*reinterpret_cast<void***>(param))[9])(reinterpret_cast<MaterialArtMatrix4x4f*>(param));
            else
                matrix = Math::Matrix4x4f::GetIdentity();
            SetMatrixParameter(name, matrix);
        }
    }
    return ok;
}
