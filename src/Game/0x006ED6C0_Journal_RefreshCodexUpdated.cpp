extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    int size();
    unsigned count() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;
    T& operator[](unsigned i) {
        if (i < this->count())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void NotifyObservers();
};
template<class T> class Attribute : public IAttribute {
public:
    int unk4;
    int unk8;
    T value;
    T* GetAddress_0xC();
    T Get();
};
}

class CodexGroup {
public:
    int pad0[0x8c / 4];
    SmartData::Attribute<bool> updated;
    void RefreshUpdated();
};

class Journal {
public:
    int pad0[0xbc / 4];
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*> > codexGroups;
    int padD8[0x20 / 4];
    SmartData::Attribute<bool> codexUpdated;
    void RefreshCodexUpdated();
};

// FUNCTION: 0x006ED6C0
void Journal::RefreshCodexUpdated()
{
    bool flag = false;
    ECBase::ECDynArray<CodexGroup*>* groups = codexGroups.GetAddress_0xC();
    unsigned i = 0;
    unsigned count = (unsigned)groups->size();
    if (count > 0) {
        do {
            (*groups)[i]->RefreshUpdated();
            bool b = (*groups)[i]->updated.Get();
            if (b != 0) {
                flag = true;
            }
            i = i + 1;
            count = (unsigned)groups->size();
        } while (i < count);
    }
    *codexUpdated.GetAddress_0xC() = flag;
    codexUpdated.NotifyObservers();
}
