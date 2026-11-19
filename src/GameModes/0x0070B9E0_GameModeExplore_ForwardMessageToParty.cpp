class Base18 { public: int x; };
class CCParty : public Base18 {
public:
    char pad0[0x18];
};
class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;
namespace Messages {
bool Send(void* param_1, void* param_2);
}
class GameModeExplore {
public:
    bool ForwardMessageToParty(void* message);
};

// FUNCTION: 0x0070B9E0
bool GameModeExplore::ForwardMessageToParty(void* message)
{
    if (g_clientExoApp->GetParty()) {
        CCParty* p = g_clientExoApp->GetParty();
        Messages::Send(message, p ? (void*)((char*)p + 0x18) : (void*)0);
    }
    return true;
}
