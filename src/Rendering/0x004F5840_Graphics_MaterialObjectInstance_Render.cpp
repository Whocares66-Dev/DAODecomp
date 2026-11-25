#include <xutility>
namespace StateOverrideStorage { using ::std::pair; }
#include "dao_vc8_intrin.h"
#include "Graphics/MaterialObjectManager.h"

// These verified headers carry independent dependency declarations.
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)

#include "Graphics/MaterialStateOverride.h"

#include "Graphics/MaterialTechnique.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#pragma intrinsic(_ReadWriteBarrier)
namespace Graphics { class MaterialParameterBlock; }
// out of line in the exe (0x005C91F0): the first element's address or 0 (the library names it std::vector::begin; it
// returns a plain pointer, so Render calls it through a pointer-to-member cast)
template<> std::vector<Graphics::MaterialPass*>::iterator std::vector<Graphics::MaterialPass*>::begin();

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
        ECBase::ECDynArray<MaterialParameterBlock*> passes;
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
        ECBase::ECDynArray<MaterialPass*>* vec = (ECBase::ECDynArray<MaterialPass*>*)(*reinterpret_cast<void* (__thiscall***)(MaterialTechnique*)>(tech))[3](tech);
        typedef MaterialPass** (std::vector<MaterialPass*>::*FirstFn)();
        MaterialPass** base = (vec->*reinterpret_cast<FirstFn>(static_cast<std::vector<MaterialPass*>::iterator (std::vector<MaterialPass*>::*)()>(&std::vector<MaterialPass*>::begin)))();
        unsigned int count;
        if (vec->RawFirst() == 0) count = 0; else count = (unsigned int)(vec->RawLast() - vec->RawFirst());
        _ReadWriteBarrier();
        if ((unsigned&)count > index) {
            do {
                MaterialPass* pass = base[index];
                this->PreparePassBlock(pass, index);
                this->ApplyPassParameters(pass, index);
                MaterialParameterBlock* value = passes[index];
                if (!(*reinterpret_cast<bool (__thiscall***)(MaterialPass*, void*, void*, void*, MaterialParameterBlock*, int)>(pass))[3](pass, p1, p2, p3, value, local18)) {
                    if (this->unk10 == 1) {
                        MaterialObjectManager* m = MaterialObjectManager::Get();
                        Graphics::MaterialObjectManager::Handle obj = m->GetObject(&s_fallbackMaterialObjectName);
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
