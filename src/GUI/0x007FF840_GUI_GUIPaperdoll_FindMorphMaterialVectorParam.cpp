extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    int pad[7];
    bool EqualsNoCase(ECString* other);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T* get(unsigned i, T* dflt) { return i < size() ? &(*this)[i] : dflt; }
};
}

extern char DAT_00C31CE8;

namespace GUI {
namespace HeadPreset {
struct MaterialVectorParam {
    ECBase::ECString material;
    ECBase::ECString parameter;
    int index;
    int unk3C; int unk40; int unk44; int unk48;
};
}

class PaperdollData {
public:
    char pad0[0x40];
    std::vector<HeadPreset::MaterialVectorParam> params;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphMaterialVectorParam(ECBase::ECString* material, ECBase::ECString* parameter, int index);
};
}

// FUNCTION: 0x007FF840
int GUI::GUIPaperdoll::FindMorphMaterialVectorParam(ECBase::ECString* material, ECBase::ECString* parameter, int index)
{
    for (unsigned i = 0; i < field_0x1E4->params.size(); ++i) {
        if (field_0x1E4->params.get(i, (HeadPreset::MaterialVectorParam*)&DAT_00C31CE8)->material.EqualsNoCase(material)
            && field_0x1E4->params.get(i, (HeadPreset::MaterialVectorParam*)&DAT_00C31CE8)->parameter.EqualsNoCase(parameter)
            && field_0x1E4->params.get(i, (HeadPreset::MaterialVectorParam*)&DAT_00C31CE8)->index == index)
            return i;
    }
    return -1;
}
