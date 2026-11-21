// Candidate for 0x00524710 GUI::GUISystem::GUISystem(const GUISystem&).

namespace std {
    class wstring {
    public:
        wstring();
        ~wstring();
        int pad[7];
    };
    template<class T> class vector {
    public:
        vector(unsigned int n);
        ~vector();
        int pad[4];
    };
    struct TreeNode {
        void* p0;
        void* p4;
        void* p8;
        char pad[9];
        unsigned char isNil;   // +0x15
    };
    class _Tree {
    public:
        ~_Tree();
        _Tree() {
            TreeNode* n = _Buynode();
            head = n;
            n->isNil = 1;
            head->p4 = head;
            head->p0 = head;
            head->p8 = head;
            size = 0;
            unk2 = 0;
        }
        TreeNode* _Buynode();
        int unk0;
        TreeNode* head;
        int size;
        int unk;
        int unk2;
    };
}

namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(); };
}
namespace ECBase { class ECString {}; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); };
template<class T, class A, class B, class C> class Attribute {
public: __declspec(nothrow) Attribute(const T& value); ~Attribute(); int pad[4];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public: Attribute(const std::wstring& value); ~Attribute(); int pad[10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void* FindMember(unsigned int); virtual ~Attribute(); int pad[0x34 / 4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
class IGUISystem : public SmartData::SmartObject {};

namespace GUI {
    class ScaleformManager;
    class GUISystem : public IGUISystem {
    public:
        GUISystem(const GUISystem& other);
        virtual void* GetClassInfo();
        virtual void* Clone();
        virtual void* RegisterClass();
        virtual void RegisterMessageHandlers();
        virtual ~GUISystem();
        std::_Tree scenes;                                                        // +0x58
        std::vector<unsigned int> cachedSceneIds;                                 // +0x6c
        bool guiVisible;                                                          // +0x7c
        int field80;                                                              // +0x80
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field84;  // +0x84
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldAC;               // +0xac
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldBC;               // +0xbc
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldCC;              // +0xcc
        int fieldDC;                                                              // +0xdc
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldE0;              // +0xe0
        int rectLeft, rectTop, rectRight, rectBottom;                             // +0xf0..
        int field100;                                                             // +0x100
        std::wstring field104;                                                    // +0x104
        ScaleformManager* scaleformManager;                                       // +0x120
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field124;              // +0x124
    };
}

// FUNCTION: 0x00524710
GUI::GUISystem::GUISystem(const GUISystem& other)
    : IGUISystem(), scenes(), cachedSceneIds(0), guiVisible(true), field80(0),
      field84(std::wstring()), fieldAC(0), fieldBC(0), fieldCC(false), fieldDC(0),
      fieldE0(false), rectLeft(0), rectTop(0), rectRight(0), rectBottom(0),
      field104(), scaleformManager(0), field124(false)
{
}






