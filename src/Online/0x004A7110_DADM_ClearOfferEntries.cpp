extern "C" void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    int unk0;
    void VectorClear(bool flag);
};

namespace ECBase {
template<class T>
class ECDynArray : public Core {
public:
    static T s_default;
    T* first;
    T* last;
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned i) {
        if (i < Size()) return (*this)[i];
        return s_default;
    }
};
}

class DADM {
public:
    class OfferEntry {
    public:
        ~OfferEntry();
    };
    char pad0[0x1ac];
    ECBase::ECDynArray<OfferEntry*> entries;  // +0x1ac
    void ClearOfferEntries();
};

// FUNCTION: 0x004A7110
void DADM::ClearOfferEntries()
{
    for (unsigned i = 0; i < entries.Size(); ++i) {
        if (entries.At(i) != 0) {
            delete entries.At(i);
            entries.At(i) = 0;
        }
    }
    entries.VectorClear(false);
}

