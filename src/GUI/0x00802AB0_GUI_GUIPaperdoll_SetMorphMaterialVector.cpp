#include <windows.h>
#include "GUI/GUIPaperdoll.h"
#include "Math/VectorUA4f.h"

template <> void std::vector<GUI::HeadPreset::MaterialVector>::push_back(const GUI::HeadPreset::MaterialVector &);

static __forceinline unsigned AppendMaterialVector(ECBase::ECDynArray<GUI::HeadPreset::MaterialVector> &materials,
                                                   const GUI::HeadPreset::MaterialVector &entry)
{
    const unsigned count = materials.InlineSize();
    materials.push_back(entry);
    return count;
}

// FUNCTION: 0x00802AB0
void GUI::GUIPaperdoll::SetMorphMaterialVector(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                               int component, const Math::VectorUA4f &vector4)
{
    const ECBase::ECString *p1 = &part;
    const ECBase::ECString *p2 = &parameter;
    int idx = FindMorphMaterialVectorParam(*p1, *p2, component);
    if (idx < 0)
    {
        HeadPreset::MaterialVector entry;
        idx = 0;
        entry.material = *p1;
        entry.parameter = *p2;
        entry.component = component;
        HeadPreset *data = field_0x1E4;
        idx = static_cast<int>(AppendMaterialVector(data->materials, entry));
    }
    HeadPreset *data = field_0x1E4;
    HeadPreset::MaterialVector &target = data->materials[static_cast<unsigned>(idx)];
    target.vector.Math::VectorUA4f::VectorUA4f(static_cast<const void *>(&vector4));
}
