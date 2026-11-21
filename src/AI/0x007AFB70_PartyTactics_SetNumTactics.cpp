extern "C" void __cdecl _invalid_parameter_noinfo();
class PartyTacticEntry;
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace SmartData {
template<class T> class Attribute {
public:
    int unk0[3];
    T value;
    T* Get();
};
}
class PartyTactics {
public:
    int pad0[0x6c / 4];
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> > tacticsList;
    int pad1[(0xa4 - 0x6c - sizeof(SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> >)) / 4];
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    void ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>*, unsigned);
    void SetNumTactics(unsigned);
};
// FUNCTION: 0x007AFB70
void PartyTactics::SetNumTactics(unsigned count)
{
    unsigned n = count;
    ResizeEntries(tacticsList.Get(), n);
    unsigned i = 0;
    ECBase::ECDynArray<PartyTacticEntry*>* p;
    while (i < ((p = customPresets.first) == 0 ? 0u : (unsigned)(customPresets.last - p))) {
        ResizeEntries(&customPresets[i], n);
        ++i;
    }
}
