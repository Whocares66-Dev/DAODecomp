#define DAO_ADOPT_STORE_TYPES
#define DAO_WSTRING_UNION_BUFFER
#define DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef RegisterClass
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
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
        virtual void* Clone();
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
        GUIScene(const std::wstring&,const std::wstring&,int,unsigned,unsigned);
        virtual void OnNotify(void*);
        virtual void OnShow();
        virtual void Close();
        virtual void Hide();
        virtual Messages::ClassInfo* GetClassInfo();
        virtual void* Clone();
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
GUI::GUIItemUpgrade::GUIItemUpgrade() : GUIScene(ECBase::ECString("ItemUpgrade"),ECBase::ECString("ItemUpgrade"),3,0,0), attrC0(std::vector<unsigned>(0)), attrDC(std::vector<unsigned>(0)) {
    {
        std::wstring s(L"GUIItemUpgrade");
        SmartData::TokenManager* tm=SmartData::TokenManager::Get();
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        tm->SetObject(h,this);
        ((SmartData::IAttribute*)tm->attr)->SetMemberName(&s,h);
    }
    SmartData::IAttribute* a = this;
    {
        std::wstring s("InactiveWeaponSetItems");
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        a->AddMember(h,&attrC0);
        a->SetMemberName(&s,h);
    }
    {
        std::wstring s("InactiveWeaponSetOwners");
        unsigned h=Crc32Wide((void*)s.c_str(),s.length());
        a->AddMember(h,&attrDC);
        a->SetMemberName(&s,h);
    }
}
