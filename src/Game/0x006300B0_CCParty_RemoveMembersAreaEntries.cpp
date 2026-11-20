extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCCreature {
public:
    void ReleaseAreaSlot();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    void RemoveMembersAreaEntries();
};

// FUNCTION: 0x006300B0
void CCParty::RemoveMembersAreaEntries()
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            c->ReleaseAreaSlot();
        }
    }
}
