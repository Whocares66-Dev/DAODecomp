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

extern char DAT_00C31C90;

namespace GUI {
namespace HeadPreset {
struct Texture {
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
};
}

class PaperdollData {
public:
    char pad0[0x50];
    std::vector<HeadPreset::Texture> tex;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    int FindMorphTexture(ECBase::ECString* part, ECBase::ECString* parameter);
};
}

// FUNCTION: 0x007FF680
int GUI::GUIPaperdoll::FindMorphTexture(ECBase::ECString* part, ECBase::ECString* parameter)
{
    for (unsigned i = 0; i < field_0x1E4->tex.size(); ++i) {
        if (field_0x1E4->tex.get(i, (HeadPreset::Texture*)&DAT_00C31C90)->a.EqualsNoCase(part)
            && field_0x1E4->tex.get(i, (HeadPreset::Texture*)&DAT_00C31C90)->b.EqualsNoCase(parameter))
            return i;
    }
    return -1;
}
