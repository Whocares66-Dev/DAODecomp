void* operator_new(unsigned int size);

namespace GUI {
class StubA {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~StubA();
    int unk4;
};

class StubB {
public:
    virtual void OnNotified(void* message);
    int unk[4];
};

class StubC {
public:
    virtual void OnNotify(void* message);
};

class StubD {
public:
    virtual void OnNotify(void* message);
};

class GUIScene : public StubA, public StubB, public StubC, public StubD {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotified(void* message);
    int pad0[(0xC0 - 0x24) / 4];
};
}

namespace GUI {
class GUITactics : public GUIScene {
public:
    GUITactics(const GUITactics& other) : GUIScene(other) {
        showCount = other.showCount;
    }
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUITactics();
    unsigned int showCount;  // 0xC0
};
}

// FUNCTION: 0x0072DBD0
void* GUI::GUITactics::Clone(void)
{
    return new GUITactics(*this);
}
