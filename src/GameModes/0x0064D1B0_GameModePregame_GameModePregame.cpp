namespace std {
template <class T> struct vector {
    int pad[4];
    ~vector();
};
struct wstring {
    int pad[7];
};
}

namespace SmartData {
template <class A, class B, class C, class D> struct Attribute {
    int pad[4];
    ~Attribute();
};
}

class GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad4;
};

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    char pad[0x14 - 4];
};
}

class BaseAt1c {
public:
    virtual void Slot0();
};

class BaseAt20 {
public:
    virtual void Slot0();
    char pad[0x64 - 4];
};

class GameModePregame : public GameMode, public Messages::MessageObserver, public BaseAt1c, public BaseAt20 {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModePregame();
    char pad84[0x8c - 0x84];
    SmartData::Attribute<bool, bool, bool, bool> member8C;
    SmartData::Attribute<int, int, int, int> member9C;
    int pad9C[3];
    std::vector<std::wstring> memberB8;
};

// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame()
{
}
