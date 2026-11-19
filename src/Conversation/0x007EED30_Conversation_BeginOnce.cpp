class GameModeDialog {
public:
    bool BeginConversation();
};

struct DialogHolder {
    char pad0[0x10];
    GameModeDialog* dialog;
};

struct AppChild {
    char pad0[0x58];
    DialogHolder* holder;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    int player;
    char pad1[0x40];
    AppChild* child;
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    char pad0[0x34];
    bool dialogueModeEntered;
    bool BeginOnce();
};

// FUNCTION: 0x007EED30
bool Conversation::BeginOnce()
{
    bool r = true;
    if (!dialogueModeEntered) {
        if (g_clientExoApp->player) {
            dialogueModeEntered = r;
            r = g_clientExoApp->child->holder->dialog->BeginConversation();
        }
    }
    return r;
}
