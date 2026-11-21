extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { if (!first) return 0; return last-first; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCCreature {
public:
    void UpdateLightSubsetIndex();
};

struct CArea { char pad0[0x680]; ECBase::ECDynArray<unsigned> creatures; };

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    CCCreature* GetCreatureById(unsigned int id);
    void RefreshAreaCreatureLightSubsets(CArea* area);
};

// FUNCTION: 0x005D6D10
void CClientExoApp::RefreshAreaCreatureLightSubsets(CArea* area)
{
    if (area != 0) {
        int count = area->creatures.size();
        for (int i = 0; (unsigned int)i < (unsigned int)count; ++i) {
            CCCreature* c = GetCreatureById(area->creatures[i]);
            if (c != 0) {
                c->UpdateLightSubsetIndex();
            }
        }
    }
}

