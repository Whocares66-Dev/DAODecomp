// Candidate for 0x006F4080 Journal::SetActivePlot.

class JournalEntry;

extern "C" void __cdecl _invalid_parameter_noinfo();

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
class ECString {
public:
    int pad0[5];
    int length;
    bool operator==(void* other);
};

template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    int size();
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& At(unsigned int i) {
        if (i < Count()) {
            return (*this)[i];
        }
        return ECBase::ECDynArray<T>::s_default;
    }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void NotifyObservers();
    int unk4[3];
};
}

class Journal {
public:
    char pad0[0x58];
    Stub plotList;
    char pad1[0xd8 - 0x58 - 1];
    SmartData::IAttribute activePlot;
    void RebuildPlotDestinations();
    void SetActivePlot(ECBase::ECString* plotResRef);
};

// FUNCTION: 0x006F4080
void Journal::SetActivePlot(ECBase::ECString* plotResRef)
{
    SmartData::IAttribute* attr = &activePlot;
    JournalEntry** active = (JournalEntry**)((Stub*)attr)->GetAddress_0xC();
    *active = 0;
    if (plotResRef->length != 0) {
        std::vector<JournalEntry*>& plots = *(std::vector<JournalEntry*>*)plotList.GetAddress_0xC();
        for (unsigned int i = 0; i < (unsigned int)plots.size(); ++i) {
            if (*plotResRef == ((Stub*)((char*)plots.At(i) + 0x58))->GetAddress_0xC()) {
                *active = plots.At(i);
                break;
            }
        }
    }
    RebuildPlotDestinations();
    attr->NotifyObservers();
}
