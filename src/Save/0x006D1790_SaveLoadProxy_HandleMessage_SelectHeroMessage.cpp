#include "SelectHeroMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// The engine's out-of-line UTF-16 assignment uses the standard string ABI.
typedef std::basic_string<unsigned short> Utf16String;
namespace std {
template<> basic_string<unsigned short>& basic_string<unsigned short>::operator=(const basic_string<unsigned short>&);
}
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Selects a hero by message index, publishes its name and save folder, then refreshes the saves.
class HeroInfo;
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned GetCount(T* begin) const {
        return begin == 0 ? 0 : (unsigned)(last - begin);
    }
    __forceinline T& ElementAt(unsigned index, T* begin) {
        if (!(index < GetCount(begin))) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T& At(unsigned index, T* begin) {
        if (begin && index < GetCount(begin)) return ElementAt(index, begin);
        return s_default;
    }


};
}
namespace SmartData {
template<class T> class NoMemberLookup {};
template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, template<class> class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    int unk4, unk8;
    T* Get();
    int padC[7];
};
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StringAttribute;
class HeroInfo { public: int pad0[0x70/4]; StringAttribute unk70; ECBase::ECString unk98; };
class SaveLoadProxy {
public:
    int pad0[0xbc/4];
    StringAttribute strBC;
    StringAttribute strE4;
    int pad10C[(0x150-0x10c)/4];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> list150;
    bool HandleMessage_SelectHeroMessage(const SelectHeroMessage&);
    void RefreshSaves();
};
// FUNCTION: 0x006D1790
bool SaveLoadProxy::HandleMessage_SelectHeroMessage(const SelectHeroMessage& msg)
{
    int idx = msg.unk4;
    if (idx >= 0) {
        ECBase::ECDynArray<HeroInfo*>* list = list150.Get();
        HeroInfo** first = list->first;
        unsigned count = list->GetCount(first);
        _ReadWriteBarrier();
        if ((unsigned)idx < count) {
            HeroInfo* h = list->At(idx, first);
            if (h != 0) {
                reinterpret_cast<Utf16String&>(*strBC.Get()).operator=(reinterpret_cast<const Utf16String&>(*h->unk70.Get()));
                strBC.NotifyObservers();
                reinterpret_cast<Utf16String&>(*strE4.Get()).operator=(reinterpret_cast<const Utf16String&>(h->unk98));
                strE4.NotifyObservers();
            }
        }
    }
    RefreshSaves();
    return true;
}


