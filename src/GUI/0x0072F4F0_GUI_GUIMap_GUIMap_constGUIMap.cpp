namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(const SynchSafePointer& other);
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
    virtual void OnNotified(void* message);
    char pad[0x10];
};
class SceneBase1c {
public:
    virtual void OnNotifierDestroyed(void* attribute);
};
class SceneBase20 {
public:
    virtual void Slot0();
    char pad[0x9c];
};
}

namespace GUI {
class GUIScene : public Stub::SceneBase0, public Stub::SceneBase8, public Stub::SceneBase1c, public Stub::SceneBase20 {
public:
    GUIScene(const GUIScene& other);
    virtual void Hide();
    virtual void OnNotified(void* attribute);
};
}

namespace GUI {
class GUIMap : public GUIScene {
public:
    GUIMap(const GUIMap& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIMap();
    virtual void OnShow();
    virtual void Close();
    virtual void OnNotifierDestroyed(void* attribute);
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

// FUNCTION: 0x0072F4F0
GUI::GUIMap::GUIMap(const GUIMap& other)
    : GUIScene(other), maskActive(other.maskActive), brushScale(other.brushScale), holder(other.holder)
{
    unkD0 = other.unkD0;
    unkD4 = other.unkD4;
    unkD8 = other.unkD8;
    unkDC = other.unkDC;
    unkE0 = other.unkE0;
    unkE4 = other.unkE4;
}
