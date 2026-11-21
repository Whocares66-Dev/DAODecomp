#include <SmartData/IAttribute.h>

class CCCreature;

namespace std {
template<> __declspec(noinline) unsigned int vector<unsigned int>::size() const;
template __declspec(noinline) void vector<CCCreature*>::push_back(CCCreature* const& value);
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
    static T s_default;

    __forceinline T& operator[](unsigned int index) {
        unsigned int count = this->_Myfirst ? this->_Mylast - this->_Myfirst : 0;
        if (index < count) {
            // VC8's checked vector subscript repeats the dynamic array's bounds check.
            unsigned int checkedCount = this->_Myfirst ? this->_Mylast - this->_Myfirst : 0;
            if (index >= checkedCount)
                _invalid_parameter_noinfo();
            return this->_Myfirst[index];
        }
        return s_default;
    }
};
}

class CCCreature {
public:
    int pad0[0x240 / 4];
    int unk240;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
template<class T> class Attribute : public IAttribute {
public:
    T* GetAddress_0xC();
};
}

class CCParty {
public:
    static void __stdcall FillSelectedCreatures(
        SmartData::Attribute<ECBase::ECDynArray<CCCreature*> >* attr,
        ECBase::ECDynArray<unsigned int>& ids, unsigned char flag);
};

// FUNCTION: 0x00635A90
void __stdcall CCParty::FillSelectedCreatures(
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*> >* attr,
    ECBase::ECDynArray<unsigned int>& ids, unsigned char flag)
{
    ECBase::ECDynArray<CCCreature*>* selected = attr->GetAddress_0xC();
    selected->Clear(false);
    for (unsigned int i = 0; i < ids.size(); ++i) {
        CCCreature* const creature = g_clientExoApp->GetCreatureById(ids[i]);
        if (creature != 0) {
            selected->push_back(creature);
            if (flag && creature->unk240)
                creature->unk240 = 0;
        }
    }
    attr->NotifyObservers();
}

