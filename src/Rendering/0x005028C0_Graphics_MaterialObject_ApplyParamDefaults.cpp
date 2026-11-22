extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Math/VectorUA4f.h"
#include "Graphics/IMemoryFootprint.h"
namespace Math {
struct Vector4f { float x, y, z, w; };

struct Matrix4x4f {
    static void* GetIdentity();
};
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
class MaterialArtParameter : public IMemoryFootprint {
public:
    virtual int GetType() = 0;
    virtual void SetStage(unsigned short);
    virtual void SetSamplerName(void*);
    virtual void SetDefault(void*);
    virtual void SetMin(void*);
    virtual void SetMax(void*);
    virtual bool Validate();
    void* GetName();

    // This flag getter shares its machine code with G2DA::IsLoaded.
    __forceinline bool HasDefault() {
        return reinterpret_cast<G2DA*>(this)->G2DA::IsLoaded();
    }

    bool unk4;
    unsigned int nameId;
    bool valid;
};
class MaterialArtTexture : public MaterialArtParameter {
public:
    void* GetDefaultName();
};
class MaterialArtFloat : public MaterialArtParameter {
public:
    virtual void vf24();
    virtual float GetMax();
    virtual const float* vf2C();
};
class MaterialArtVector4f : public MaterialArtParameter {
public:
    virtual ECBase::ECDynArray<Math::VectorUA4f>* GetValuePointer();
    unsigned int unk10;
};
class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    virtual Math::Matrix4x4f* vf24();
};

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

// FUNCTION: 0x005028C0
bool Graphics::MaterialObject::ApplyParamDefaults(std::vector<Graphics::MaterialArtParameter*>& params)
{
    bool ok = true;
    for (unsigned int idx = params.size(); idx != 0; ) {
        MaterialArtParameter* param = params.atOrDefault(--idx);
        void* name = param->GetName();
        if (param->GetType() == 0) {
            if (!HasTextureParameter(name) && param->HasDefault()) {
                SetTextureParameterByName(name, static_cast<MaterialArtTexture*>(param)->GetDefaultName());
            }
        } else if (param->GetType() == 1) {
            if (!HasFloatParameter(name)) {
                if (param->HasDefault()) {
                    const float* value = static_cast<MaterialArtFloat*>(param)->vf2C();
                    SetFloatParameter(name, *value);
                } else {
                    SetFloatParameter(name, 0.0f);
                }
            }
        } else if (param->GetType() == 2) {
            if (!HasVector4Parameter(name)) {
                if (param->HasDefault()) {
                    ECBase::ECDynArray<Math::VectorUA4f>* values =
                        static_cast<MaterialArtVector4f*>(param)->GetValuePointer();
                    unsigned int count = values->first == 0 ? 0 : (unsigned int)(values->last - values->first);
                    if (count == 1)
                        SetVector4Parameter(name, *values->At(0));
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
        } else if (param->GetType() == 5 && !HasMatrixParameter(name)) {
            void* matrix;
            if (param->HasDefault())
                matrix = static_cast<MaterialArtMatrix4x4f*>(param)->vf24();
            else
                matrix = Math::Matrix4x4f::GetIdentity();
            SetMatrixParameter(name, matrix);
        }
    }
    return ok;
}
