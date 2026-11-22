#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)

// These verified headers carry independent dependency declarations.
#define wstring SemanticWString
#define IMemoryFootprint SemanticMemoryFootprint
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef wstring

extern "C" void __cdecl _invalid_parameter_noinfo();
#define _invalid_parameter_noinfo override_invalid_parameter_noinfo
#define wstring OverrideWString
#define MaterialObjectInstance OverrideMaterialObjectInstance
#define MaterialTechnique OverrideMaterialTechnique
#define MaterialSemantic OverrideMaterialSemantic
#include "Graphics/MaterialStateOverride.h"  // verified class header (tools/adopt.py)
#undef MaterialSemantic
#undef MaterialTechnique
#undef MaterialObjectInstance
#undef wstring
#undef _invalid_parameter_noinfo

#define _WINDOWS_
#define wstring TechniqueWString
#define MaterialPass TechniqueMaterialPass
#define vector TechniqueVector
#define IMemoryFootprint TechniqueMemoryFootprint
#include "Graphics/MaterialTechnique.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef MaterialPass
#undef vector
#undef wstring
#pragma intrinsic(_ReadWriteBarrier)
namespace Graphics { class MaterialParameterBlock; }

namespace std {

    template<> struct vector<Graphics::MaterialParameterBlock*> {
        typedef Graphics::MaterialParameterBlock* T;
        int unk0;
        T* first;
        T* last;
        T* end;
        T* begin();
        static T s_default;
        __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
        __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
        __forceinline T& AtOrDefault(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    };
}

namespace Graphics {
    class MaterialObjectInstance {
    public:
        virtual ~MaterialObjectInstance();
        virtual void GetMemoryFootprint(int*,int*);
        virtual bool Render(void* p1, void* p2, void* p3);
        void SetSemanticOverride(void* mat, int clear);
        void SetInstanceOverride(void* inst, int clear);
        void ApplyPassParameters(MaterialPass* pass, unsigned int index);
        void PreparePassBlock(MaterialPass* pass, unsigned int index);
        void SetMaterialObject(void* objectHandle);

        static std::wstring s_fallbackMaterialObjectName;

        char pad4[8];
        MaterialSemantic* semantic;
        unsigned char unk10;
        char pad11[0x2c - 0x11];
        std::vector<MaterialParameterBlock*> passes;
        MaterialSemantic* sem3c;
        int unk40;
        MaterialObjectInstance* inst44;
        int unk48;
        char pad4c[0xb4 - 0x4c];
        MaterialStateOverride stateOverride;
    };
}

// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void* p1, void* p2, void* p3)
{
    unsigned int index = 0;
    if (this->inst44 != 0) {
        bool r = this->inst44->Render(p1, p2, p3);
        if (this->unk48 == 1)
            this->SetInstanceOverride(0, 0);
        return r;
    }
    MaterialSemantic* overrideSemantic = this->sem3c;
    bool b8 = overrideSemantic != 0;
    MaterialSemantic* sem;
    int local18 = 0;
    if (!b8) {
        if (this->stateOverride.dirty != 0)
            this->stateOverride.Apply();
        sem = this->semantic;
        if (this->stateOverride.pad1 != 0) {
            float* op = this->stateOverride.opacityValue;
            if (op != 0 && *op == 0.0f)
                return true;
            local18 = 1;
        }
    }
    else { sem = overrideSemantic; }
    if (sem != 0) {
        MaterialTechnique* tech = (MaterialTechnique*)sem->GetTechnique();
        std::vector<MaterialPass*>* vec = (std::vector<MaterialPass*>*)(*reinterpret_cast<void* (__thiscall***)(MaterialTechnique*)>(tech))[3](tech);
        MaterialPass** base = (MaterialPass**)vec->begin();
        unsigned int count;
        if (vec->first == 0) count = 0; else count = (unsigned int)(vec->last - vec->first);
        _ReadWriteBarrier();
        if ((unsigned&)count > index) {
            do {
                MaterialPass* pass = base[index];
                this->PreparePassBlock(pass, index);
                this->ApplyPassParameters(pass, index);
                MaterialParameterBlock* value = passes.AtOrDefault(index);
                if (!(*reinterpret_cast<bool (__thiscall***)(MaterialPass*, void*, void*, void*, MaterialParameterBlock*, int)>(pass))[3](pass, p1, p2, p3, value, local18)) {
                    if (this->unk10 == 1) {
                        MaterialObjectManager* m = MaterialObjectManager::Get();
                        Multithreading::SynchSafePointer<int> obj = m->GetObject(&s_fallbackMaterialObjectName);
                        this->SetMaterialObject(&obj);
                        this->unk10 = 0;
                    }
                    break;
                }
                index++;
            } while (index < (unsigned&)count);
        }
        if (b8 && this->unk40 == 1)
            this->SetSemanticOverride(0, 0);
    }
    return false;
}
