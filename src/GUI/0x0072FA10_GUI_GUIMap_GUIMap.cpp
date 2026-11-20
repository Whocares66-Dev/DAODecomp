namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    int data;
};
}

namespace Stub {
class SceneBase0 {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SceneBase0();
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    int pad0;
};
class SceneBase8 {
public:
    virtual void OnNotify(void* message);
    char pad[0x10];
};

class SceneBase20 {
public:
    virtual void Slot0();
    char pad[0x9c];
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData { class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification; template<class A, class B, class C, class D> class Attribute { public: virtual void FindMember(); }; }

namespace GUI {
class GUIScene : public Stub::SceneBase0, public Stub::SceneBase8, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Stub::SceneBase20 {
public:
    GUIScene(const GUIScene& other);
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void Hide();
    virtual void OnNotify(void* attribute);
};
}

namespace GUI {
class GUIMap : public GUIScene {
public:
    GUIMap();
    void CreateMaskResources();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIMap();
    virtual void OnShow();
    virtual void Close();
    virtual void Slot0();
    bool maskActive;
    float brushScale;
    Multithreading::SynchSafePointer holder;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
};
}

// FUNCTION: 0x0072FA10
GUI::GUIMap::GUIMap()
    : GUIScene(L"Map", L"Map", 3, 10, 0), maskActive(false), brushScale(0.0f), holder(0)
{
    unkD0 = 0;
    unkD4 = 0;
    unkD8 = 0;
    unkDC = 0;
    unkE0 = 0;
    unkE4 = 0;
    CreateMaskResources();
}
