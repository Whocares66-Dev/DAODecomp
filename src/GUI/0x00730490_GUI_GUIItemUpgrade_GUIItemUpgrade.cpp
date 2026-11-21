namespace std {
    class wstring {
        public:
        int allocator;
        union {
            wchar_t buf[8];
            wchar_t* ptr;
        };
        unsigned length, capacity;
        wstring(const char*);
        wstring(const wchar_t*);
        ~wstring();
        wchar_t* c_str() {
            wchar_t* p = ptr;
            if (capacity < 8) p = buf;
            return p;
        }
    };
    template<class T> class vector {
        public:
        int data[4];
        vector(unsigned);
        ~vector() {
            _Tidy();
        } void _Tidy();
    };
}
namespace ECBase {
    class ECString : public std::wstring {
        public:
        ECString(const char* s) : std::wstring(s) {}
    };
}
namespace Messages {
    class MessageReceiver {
        public:
        virtual void* GetClassInfo();
        virtual void* Clone();
        virtual void* RegisterClass();
        virtual void RegisterMessageHandlers();
        virtual ~MessageReceiver();
        int unk4;
    };
    class Observer {
        public:
        virtual void OnNotify(void*);
        virtual void OnNotifierDestroyed(void*);
        virtual ~Observer();
        int observed[4];
    };
    class MessageObserver : public MessageReceiver, public Observer {
        public:
        virtual void OnNotify(void*);
    };
    class Observable {
        public:
        virtual ~Observable();
        int unk4[2];
    };
}
namespace ECBase {
    template<class T> class ECDynArray;
    template<class T> class ECHashParams;
    template<class K,class V,class P> class ECHashMap;
}
class ObjectIDArrayMemberLookup;
namespace SmartData {
    class IAttribute {
        public:
        virtual void FindMember();
        virtual ~IAttribute();
        virtual void HasMember();
        virtual void AddMember(unsigned,void*);
        virtual void RemoveMember();
        virtual void SetMemberName(void*,unsigned);
    };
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
        virtual void FindMember();
        virtual void AddMember(unsigned,void*);
        virtual void RemoveMember();
        virtual void SetMemberName(void*,unsigned);
    };
    class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
        public:
        virtual void* GetClassInfo();
        virtual void* Clone();
        virtual void* RegisterClass();
        virtual ~SmartObject();
        int unk2c[11];
    };
    class TokenManager {
        public:
        int unk0;
        IAttribute attr;
        static TokenManager* Get();
        void SetObject(unsigned,SmartObject*);
    };
}
unsigned Crc32Wide(void*,int);
namespace GUI {
    class GUIScene : public SmartData::SmartObject {
        public:
        GUIScene(const std::wstring&,const std::wstring&,int,unsigned,unsigned);
        virtual void OnNotify(void*);
        virtual void OnShow();
        virtual void Close();
        virtual void Hide();
        virtual void* GetClassInfo();
        virtual void* Clone();
        virtual void* RegisterClass();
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
        unsigned h=Crc32Wide(s.c_str(),s.length);
        tm->SetObject(h,this);
        tm->attr.SetMemberName(&s,h);
    }
    SmartData::IAttribute* a = this;
    {
        std::wstring s("InactiveWeaponSetItems");
        unsigned h=Crc32Wide(s.c_str(),s.length);
        a->AddMember(h,&attrC0);
        a->SetMemberName(&s,h);
    }
    {
        std::wstring s("InactiveWeaponSetOwners");
        unsigned h=Crc32Wide(s.c_str(),s.length);
        a->AddMember(h,&attrDC);
        a->SetMemberName(&s,h);
    }
}
