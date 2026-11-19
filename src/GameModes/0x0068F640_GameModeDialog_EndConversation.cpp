class Conversation;

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeDialog {
public:
    char pad0[0x1c8];
    Conversation* conversation;
    Conversation* pendingConversation;
    char pad1[0x2bc - 0x1d0];
    bool finished;
    bool guiShown;

    void ResetConversationState();
    void MarkFinished();
    void EndConversation(Conversation* conversation);
};

// FUNCTION: 0x0068F640
void GameModeDialog::EndConversation(Conversation* conversation)
{
    finished = true;
    if (pendingConversation == conversation) {
        pendingConversation = 0;
        return;
    }
    if (this->conversation == conversation) {
        this->conversation = 0;
    }
    ResetConversationState();
    if (guiShown != false) {
        g_clientExoApp->guiSystem->vf8C();
        guiShown = false;
    }
    MarkFinished();
}
