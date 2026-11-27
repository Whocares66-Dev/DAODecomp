#include <windows.h>
#include "GUI/GUIPaperdoll.h"
#include "Math/VectorUA4f.h"

template<> void std::vector<GUI::HeadPreset::MaterialVector>::push_back(const GUI::HeadPreset::MaterialVector&);

static __forceinline unsigned MatVecSize(const ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>* v)
{
    return v->RawFirst() == 0 ? 0 : (unsigned)(v->RawLast() - v->RawFirst());
}

static __forceinline GUI::HeadPreset::MaterialVector& MatVecCheckedAt(ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>* v, unsigned i)
{
    if (!(i < MatVecSize(v))) _invalid_parameter_noinfo();
    return v->RawFirst()[i];
}

static __forceinline GUI::HeadPreset::MaterialVector* MatVecGet(ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>* v, unsigned i)
{
    return i < MatVecSize(v) ? &MatVecCheckedAt(v, i) : &ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::s_default;
}

// FUNCTION: 0x00802AB0
void GUI::GUIPaperdoll::SetMorphMaterialVector(const ECBase::ECString& part, const ECBase::ECString& parameter, int component, const Math::VectorUA4f& vector4)
{
    const ECBase::ECString* p1 = &part;
    const ECBase::ECString* p2 = &parameter;
    int idx = FindMorphMaterialVectorParam(*p1, *p2, component);
    if (idx < 0) {
        HeadPreset::MaterialVector entry;
        idx = 0;
        entry.material = *p1;
        entry.parameter = *p2;
        entry.component = component;
        HeadPreset* data = field_0x1E4;
        idx = (int)data->materials.Count();
        data->materials.push_back(entry);
    }
    ECBase::ECDynArray<HeadPreset::MaterialVector>* v = &field_0x1E4->materials;
    char* target = (char*)MatVecGet(v, (unsigned)idx);
    ((Math::VectorUA4f*)(target + 0x3c))->Math::VectorUA4f::VectorUA4f(&vector4);
}
