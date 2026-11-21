extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Selects a hero by message index, publishes its name and save folder, then refreshes the saves.
namespace std {
class wstring { public: int pad[7]; wstring& operator=(const wstring&); };
}
class HeroInfo;
namespace ECBase {
class ECString { public: std::wstring text; int unk1C; };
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
class IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~IAttribute();
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
};
template<class T, template<class> class L, class S, class N> class Attribute : public IAttribute {
public:
    int unk4, unk8;
    T* Get();
    int padC[7];
};
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StringAttribute;
class HeroInfo { public: int pad0[0x70/4]; StringAttribute unk70; ECBase::ECString unk98; };
class SelectHeroMessage { public: int unk0; int index; };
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
    int idx = msg.index;
    if (idx >= 0) {
        ECBase::ECDynArray<HeroInfo*>* list = list150.Get();
        HeroInfo** first = list->first;
        unsigned count = list->GetCount(first);
        _ReadWriteBarrier();
        if ((unsigned)idx < count) {
            HeroInfo* h = list->At(idx, first);
            if (h != 0) {
                strBC.Get()->text.operator=(h->unk70.Get()->text);
                strBC.NotifyObservers();
                strE4.Get()->text.operator=(h->unk98.text);
                strE4.NotifyObservers();
            }
        }
    }
    RefreshSaves();
    return true;
}


