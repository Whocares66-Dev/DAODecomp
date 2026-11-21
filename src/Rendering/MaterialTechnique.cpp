#include "../../include/Graphics/MaterialTechnique.h"

namespace Graphics { class MaterialEffectPass { public: bool Validate(); }; }
class MaterialPass { public: virtual ~MaterialPass(); };
class Core { public: void VectorClear(int); };

// From src/Rendering/0x00506E40_Graphics_MaterialTechnique_ValidatePasses.cpp
// FUNCTION: 0x00506E40
bool Graphics::MaterialTechnique::ValidatePasses()
{
    if (unk21 == 1) {
        return true;
    }
    int count = reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).size();
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        Graphics::MaterialPass* p = *reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).At(i);
        if (!p->Load()) {
            return false;
        }
    }
    unk21 = 1;
    return true;
}

// From src/Rendering/0x00506EB0_Graphics_MaterialTechnique_GetPass.cpp
// FUNCTION: 0x00506EB0
void* Graphics::MaterialTechnique::GetPass(unsigned int index)
{
    if (reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).size() <= index)
        return 0;
    return *reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).At(index);
}

// From src/Rendering/0x00506F00_Graphics_MaterialTechnique_Validate.cpp
// FUNCTION: 0x00506F00
bool Graphics::MaterialTechnique::Validate() {
 if (reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).size() == 0) unk20 = false;
 int count = reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).size();
 for (unsigned i = 0; i < (unsigned)count; ++i) {
  MaterialEffectPass* pass = (MaterialEffectPass*)*reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).At(i);
  if (!pass->Validate()) { unk20 = false; break; }
 }
 return unk20;
}

// From src/Rendering/0x00506F80_Graphics_MaterialTechnique_GetMemoryFootprint.cpp
// FUNCTION: 0x00506F80
void Graphics::MaterialTechnique::GetMemoryFootprint(unsigned* systemBytes, unsigned* otherBytes)
{
    unsigned tmpA, tmpB;
    unsigned* piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + 0x40;
    *piVar2 = *piVar2 + name.unk18 * 2;
    int count;
    if (vec.first == 0) {
        count = 0;
    } else {
        count = (int)(vec.last - vec.first);
    }
    for (int i = 0; i < count; ++i) {
        ECBase::ECDynArray<Graphics::MaterialPass*>& passes = *reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>*>(&vec.first);
        reinterpret_cast<IMemoryFootprint*>(*reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).At(i))->GetMemoryFootprint(&tmpA, &tmpB);
        *piVar2 = *piVar2 + tmpA;
        *otherBytes = tmpB + *otherBytes;
    }
}

// From src/Rendering/0x00507020_Graphics_MaterialTechnique_VisitShaders.cpp
// FUNCTION: 0x00507020
void Graphics::MaterialTechnique::VisitShaders(void* visitor) {
    for (unsigned int i = 0; i < reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).size(); ++i) {
        (*reinterpret_cast<ECBase::ECDynArray<Graphics::MaterialPass*>&>(vec.first).At(i))->VisitShaders(visitor);
    }
}

// From src/Rendering/0x00507080_Graphics_MaterialTechnique_MaterialTechnique.cpp
// FUNCTION: 0x00507080
Graphics::MaterialTechnique::MaterialTechnique()
    : name(), unk20(1), unk21(0), unk22(1), pr(), vec(0)
{
}

// From src/Rendering/0x00507100_Graphics_MaterialTechnique_MaterialTechnique.cpp
// FUNCTION: 0x00507100
Graphics::MaterialTechnique::~MaterialTechnique()
{
    std::vector<void*>* v = &vec;
    ECBase::ECDynArray< ::MaterialPass*>* d = (ECBase::ECDynArray< ::MaterialPass*>*)&v->first;
    int n = d->size();
    for (unsigned i = 0; i < (unsigned)n; ++i) {
        ::MaterialPass** p = d->At(i);
        delete *p;
        p = d->At(i);
        *p = 0;
    }
    ((Core*)v)->VectorClear(0);
}

// From src/Rendering/0x00507200_Graphics_MaterialTechnique_AddPass.cpp
// FUNCTION: 0x00507200
void Graphics::MaterialTechnique::AddPass(MaterialPass* pass)
{
    if (pass) {
        if (!pass->vf1C()) {
            unk22 = 0;
        }
        reinterpret_cast<VertexStreamMask&>(pr).Merge(*pass->GetVertexStreamMask());
        vec.push_back(reinterpret_cast<void*&>(pass));
    }
}

