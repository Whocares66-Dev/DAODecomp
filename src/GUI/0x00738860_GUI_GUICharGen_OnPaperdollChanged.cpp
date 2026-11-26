#include <vector>
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline unsigned Size() const {
        struct Range { T* first; T* last; };
        const Range& range = *(const Range*)&this->_Myfirst;
        if (!range.first)
            return 0;
        return range.last - range.first;
    }

    __forceinline T* At(unsigned i) {
        if (i < this->size())
            return &std::vector<T>::operator[](i);
        return &s_default;
    }
};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class CustomStorage {};


template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
    T* GetAddress_0xC();
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);

    __forceinline void Refresh() { NotifyObservers(); }
};
}

namespace GUI {
template<class T> class AppearanceSlider {
public:
    int pad0[0x9c / 4];
    SmartData::Attribute<T, SmartData::NoMemberLookup,
        SmartData::CustomStorage, SmartData::ObserverNotification> attr9c;
};

class GUICharGen {
public:
    int pad0[0x134 / 4];
    SmartData::Attribute<ECBase::ECDynArray<AppearanceSlider<float>*>,
        SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> attr134;
    void OnPaperdollChanged();
};
}

// FUNCTION: 0x00738860
void GUI::GUICharGen::OnPaperdollChanged()
{
    unsigned i = 0;
    // The callback receives the IPaperdollLister subobject at GUICharGen + 0xc4.
    GUICharGen* owner = (GUICharGen*)((char*)this - 0xc4);
    ECBase::ECDynArray<AppearanceSlider<float>*>* arr = owner->attr134.GetAddress_0xC();
    for (; i < (unsigned)arr->Size(); ++i) {
        (*arr->At(i))->attr9c.Refresh();
    }
}
