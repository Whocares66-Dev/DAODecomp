// Candidate for 0x00756950 CCItem::CollectProperties.
#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& Checked(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->size()) return this->Checked(i);
        return s_default;
    }
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

template<class T, class L, class S, class N> class Attribute {
public:
    int pad[4];
    T Get();
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

namespace SmartData {
template<class E, class L, class S, class N>
class Attribute<ECBase::ECDynArray<E>, L, S, N> {
public:
    int pad0[3];
    ECBase::ECDynArray<E> value;
    __declspec(noinline) ECBase::ECDynArray<E>& Get() { return value; }
};
}
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> RuneSlots;
typedef SmartData::Attribute<ECBase::ECDynArray<IntAttr>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Properties;

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

class CCItem;
class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCItem {
public:
    int pad0[0x4BC / 4];
    RuneSlots runeSlots;
    int pad1[(0x680 - 0x4BC - 0x1C) / 4];
    Properties properties;
    void CollectProperties(std::vector<unsigned int>* out, char includeRunes);
};

// FUNCTION: 0x00756950
void CCItem::CollectProperties(std::vector<unsigned int>* out, char includeRunes)
{
    unsigned int i = 0;
    for (; i < properties.Get().size(); ++i) {
        unsigned int id = properties.Get()[i].Get();
        if (((Core*)out)->VectorIndexOf(&id) == -1)
            out->push_back(id);
    }
    if (includeRunes == 1) {
        for (i = 0; i < runeSlots.Get().size(); ++i) {
            CCItem* item = g_clientExoApp->GetItemById(runeSlots.Get()[i]);
            if (item != 0)
                item->CollectProperties(out, 1);
        }
    }
}
