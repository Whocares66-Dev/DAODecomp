class Orders {
public:
    void UseObject(int a, int b, unsigned short c);
};

struct ExoX {
    char pad0[0xac];
    Orders* orders;
};

struct ExoApp {
    char pad0[0x114];
    ExoX* x;
};

extern ExoApp* g_clientExoApp;

struct UseObjectMessage {
    int unk0;
    int unk4;
    int unk8;
    unsigned short unkC;
};

#include <GameModeExplore.h>

// FUNCTION: 0x0070BC60
bool GameModeExplore::HandleMessage_PerformUseObjectMessage(const ::PerformUseObjectMessage& messageRef)
{
    UseObjectMessage* message = (UseObjectMessage*)&messageRef;
    g_clientExoApp->x->orders->UseObject(message->unk4, message->unk8, message->unkC);
    return true;
}
