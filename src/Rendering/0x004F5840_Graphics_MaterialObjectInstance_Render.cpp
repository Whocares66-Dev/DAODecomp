#include "dao_vc8_intrin.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#pragma intrinsic(_ReadWriteBarrier)
// out of line in the exe (0x005C91F0): the first element's address or 0 (the library names it std::vector::begin; it
// returns a plain pointer, so Render calls it through a pointer-to-member cast)
template<> std::vector<Graphics::MaterialPass*>::iterator std::vector<Graphics::MaterialPass*>::begin();

// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void* p1, void* p2, void* p3)
{
    unsigned int index = 0;
    if (inst44 != 0) {
        bool r = inst44->Render(p1, p2, p3);
        if (unk48 == 1)
            SetInstanceOverride(0, 0);
        return r;
    }
    MaterialSemantic* overrideSemantic = semanticOverride.first;
    bool hasOverride = overrideSemantic != 0;
    MaterialSemantic* sem;
    int force = 0;
    if (!hasOverride) {
        if (stateOverride.dirty != 0)
            stateOverride.Apply();
        sem = semantic;
        if (stateOverride.pad1 != 0) {
            float* opacity = stateOverride.opacityValue;
            if (opacity != 0 && *opacity == 0.0f)
                return true;
            force = 1;
        }
    }
    else { sem = overrideSemantic; }
    if (sem != 0) {
        MaterialTechnique* technique = (MaterialTechnique*)sem->GetTechnique();
        std::vector<MaterialPass*>* passes = technique->vf0C();
        typedef MaterialPass** (std::vector<MaterialPass*>::*FirstFn)();
        MaterialPass** first = (passes->*reinterpret_cast<FirstFn>(static_cast<std::vector<MaterialPass*>::iterator (std::vector<MaterialPass*>::*)()>(&std::vector<MaterialPass*>::begin)))();
        ECBase::ECDynArray<MaterialPass*>* array = static_cast<ECBase::ECDynArray<MaterialPass*>*>(passes);
        unsigned int count;
        if (array->RawFirst() == 0) count = 0; else count = (unsigned int)(array->RawLast() - array->RawFirst());
        _ReadWriteBarrier();
        if ((unsigned&)count > index) {
            do {
                MaterialPass* pass = first[index];
                PreparePassBlock(pass, index);
                ApplyPassParameters(pass, index);
                MaterialParameterBlock* block = passBlocks[index];
                if (!pass->Apply(p1, p2, p3, block, force)) {
                    if (flag10 == 1) {
                        MaterialObjectManager* m = MaterialObjectManager::Get();
                        MaterialObjectManager::Handle fallback = m->GetObject(&s_fallbackMaterialObjectName);
                        SetMaterialObject(&fallback);
                        flag10 = 0;
                    }
                    break;
                }
                index++;
            } while (index < (unsigned&)count);
        }
        if (hasOverride && semanticOverride.second == 1)
            SetSemanticOverride(0, 0);
    }
    return false;
}
