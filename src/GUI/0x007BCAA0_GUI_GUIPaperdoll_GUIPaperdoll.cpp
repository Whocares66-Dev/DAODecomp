#include <map>
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "GUI/GUIPaperdoll/Command.h"  // verified class header (tools/adopt.py)
// SmartObject and its notifier use the same Messages::Observer declaration.
#define DAO_USE_MESSAGE_OBSERVER_BASE
#include "SmartData/TokenStringNotifier.h"  // verified class header (tools/adopt.py)
#undef DAO_USE_MESSAGE_OBSERVER_BASE

class CCCreature;
class MorphModel {
public:
    virtual ~MorphModel();
};
class VObj {
public:
    virtual ~VObj();
};

namespace General {
class SafePointer {
public:
    void* target;
    bool weak;
    SafePointer& Assign(void* object);
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer : public General::SafePointer {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& other);
    void Release();
    __forceinline ~SynchSafePointer() { Release(); }
};
}

namespace ECBase {
template<class K> class ECHashParams;
template<class K, class V, class P>
struct ECHashMap {
    int pad[12];
};

template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void DeleteAllVirtual(unsigned char freeStorage);
    void DestroyAll(char freeStorage);
    __forceinline unsigned int Size() const {
        if (!this->_Myfirst)
            return 0;
        return this->_Mylast - this->_Myfirst;
    }
    __forceinline T& At(unsigned int i) {
        if (!this->_Myfirst || i >= Size())
            return s_default;
        if (i >= Size())
            _invalid_parameter_noinfo();
        return this->_Myfirst[i];
    }
};
}

namespace SmartData {
class NoMemberLookup {};
class PointerMemberLookup {};
template<class T> class IndexedPointerMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    T* Get();
    int pad4[2];
    T value;
};

// Partial primary and secondary base declarations from the matched
// SmartObject destructor at 0x005C5B30.
class AttrBase {
public:
    virtual void* FindMember();
};
class AttrSub {
public:
    virtual ~AttrSub();
};

template<class K, class V, class P, class L, class S, class N>
class Attribute<ECBase::ECHashMap<K, V, P>, L, S, N> : public AttrBase, public AttrSub {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    int pad8[13];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    int unk58;
};

}

namespace GUI {
class HeadPreset {
public:
    struct ModelWeight;
    ~HeadPreset();
};

namespace GUIPaperdoll {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    class CharData;
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPaperdoll();
    void Teardown();
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handle);

    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;
    int pad6C[3];
    Multithreading::SynchSafePointer<int> sync78;
    int pad80[3];
    SmartData::TokenStringNotifier tsn8C;
    int unkD8;
    std::map<unsigned int, int> tree;
    int padE8[2];
    std::vector<unsigned int> vecF0;
    SmartData::Attribute<ECBase::ECDynArray<CharData*>, SmartData::IndexedPointerMemberLookup<CharData>,
        SmartData::InternalStorage, SmartData::ObserverNotification> attr100;
    int pad11C[10];
    SmartData::Attribute<int, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> attr144;
    SmartData::Attribute<bool, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> attr154;
    int pad164[27];
    MorphModel* field1D0;
    std::vector<std::wstring> vec1D4;
    HeadPreset* headPreset;
    std::vector<HeadPreset::ModelWeight> vec1E8;
    int pad1F8[50];
    std::vector<std::pair<std::wstring, int> > tattoos;
    int pad2D0[3];
    ECBase::ECDynArray<Command*> commands;
    int pad2EC[3];
    VObj* unk2F8;
    std::vector<std::wstring> vec2FC;
    int unk30C;
    Multithreading::SynchSafePointer<int> sync310;
    static Multithreading::SynchSafePointer<int> s_pendingHeadMorph;
};
}

}

namespace std {
template<> vector<wstring>::~vector();
template<> void vector<GUI::GUIPaperdoll::Command*>::_Tidy() throw();
template<> void vector<unsigned int>::_Tidy() throw();
template<> void vector<GUI::HeadPreset::ModelWeight>::_Tidy();
template<> void vector<pair<wstring, int> >::_Tidy();
}

// FUNCTION: 0x007BCAA0
GUI::GUIPaperdoll::GUIPaperdoll::~GUIPaperdoll() {
    if (commands.Size())
        commands.At(0)->Finish();
    commands.DeleteAllVirtual(false);
    Teardown();
    SetTextureHandle(Multithreading::SynchSafePointer<int>(0));
    attr100.Get()->DestroyAll(false);
    attr100.NotifyObservers();
    delete field1D0;
    delete headPreset;
    delete unk2F8;
    s_pendingHeadMorph.Assign(0);
}
