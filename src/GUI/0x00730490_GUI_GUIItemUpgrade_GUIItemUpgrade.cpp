#define DAO_ADOPT_STORE_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef RegisterClass
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Integer storage preserves the original EH-only cookie frame under VC8 /GS.
// The live object is a real ECString; its constructors, destructor and public API
// manage all string storage. No string representation is inspected here.
namespace {
class LocalString {
    unsigned storage[(sizeof(ECBase::ECString) + sizeof(unsigned) - 1) / sizeof(unsigned)];
    typedef char StorageAlignment[__alignof(unsigned) >= __alignof(ECBase::ECString) ? 1 : -1];
    LocalString(const LocalString&);
    LocalString& operator=(const LocalString&);
public:
    __forceinline LocalString(const char* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline LocalString(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~LocalString() { get().~ECString(); }
    __forceinline ECBase::ECString& get() { return *(ECBase::ECString*)storage; }
    __forceinline operator const ECBase::ECString&() { return get(); }
    __forceinline const wchar_t* c_str() { return get().c_str(); }
    __forceinline unsigned length() { return get().length(); }
};
}
namespace std {
    template<> class vector<unsigned, allocator<unsigned> > {
    public:
        int data[4];
        vector(unsigned);
        ~vector() { _Tidy(); }
        void _Tidy();
    };
}
namespace ECBase {
    template<class T> class ECDynArray;
    template<class T> class ECHashParams;
    template<class K,class V,class P> class ECHashMap;
}
class ObjectIDArrayMemberLookup;
namespace SmartData {
    class NamedMemberLookup;
    class InternalStorage;
    class ObserverNotification;
    template<class T,class U,class V,class W> class Attribute {
        public:
        Attribute(std::vector<unsigned>&);
        ~Attribute();
        int unk[7];
    };
    template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
        public:
        virtual void* FindMember(unsigned);
        virtual void AddMember(unsigned,void*);
        virtual void RemoveMember(unsigned);
        virtual unsigned char SetMemberName(void*,unsigned);
        virtual void* GetMemberName(unsigned);
        virtual void vf20();
        virtual void NotifyObservers();
        virtual void SetFromText(void*);
        virtual void* GetTextInto(void*);
        virtual void* GetText(void*);
        virtual double GetNumber();
        virtual int* GetTypeTag();
        virtual bool SetFromAttribute(void*);
        virtual void* CreateMemberIterator();
        int unkC;
    };
    class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
        public:
        virtual Messages::ClassInfo* GetClassInfo();
        virtual Messages::MessageObserver* Clone();
        virtual int RegisterClass();
        virtual ~SmartObject();
        int unk2c[11];
    };
    class TokenManager {
        public:
        int unk0;
        unsigned char attr[4];
        static TokenManager* Get();
        void SetObject(unsigned,SmartObject*);
    };
}
namespace GUI {
    class GUIScene : public SmartData::SmartObject {
        public:
        GUIScene(const ECBase::ECString&,const ECBase::ECString&,int,unsigned,unsigned);
        virtual void OnNotify(void*);
        virtual void OnShow();
        virtual void Close();
        virtual void Hide();
        virtual Messages::ClassInfo* GetClassInfo();
        virtual Messages::MessageObserver* Clone();
        virtual int RegisterClass();
        virtual ~GUIScene();
        int unk58[26];
    };
    class GUIItemUpgrade : public GUIScene {
        public:
        GUIItemUpgrade();
        virtual ~GUIItemUpgrade();
        virtual void OnShow();
        virtual void Close();
        SmartData::Attribute<ECBase::ECDynArray<unsigned>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC0, attrDC;
    };
}
// FUNCTION: 0x00730490
GUI::GUIItemUpgrade::GUIItemUpgrade() : GUIScene(LocalString("ItemUpgrade"),LocalString("ItemUpgrade"),3,0,0), attrC0(std::vector<unsigned>(0)), attrDC(std::vector<unsigned>(0)) {
    {
        LocalString s(L"GUIItemUpgrade");
        SmartData::TokenManager* tm=SmartData::TokenManager::Get();
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        tm->SetObject(h,this);
        ((SmartData::IAttribute*)tm->attr)->SetMemberName(&s.get(),h);
    }
    SmartData::IAttribute* a = this;
    {
        LocalString s("InactiveWeaponSetItems");
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        a->AddMember(h,&attrC0);
        a->SetMemberName(&s.get(),h);
    }
    {
        LocalString s("InactiveWeaponSetOwners");
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        a->AddMember(h,&attrDC);
        a->SetMemberName(&s.get(),h);
    }
}
