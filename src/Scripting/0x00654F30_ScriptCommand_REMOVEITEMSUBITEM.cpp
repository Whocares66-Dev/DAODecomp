#include <windows.h>

namespace Messages {
class Message {
public:
    Message();
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};
}

class DetachRuneFromItemMessage : public Messages::Message {
public:
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    int runeId;
};

class CCItem {
public:
    void HandleMessage_DetachRuneFromItemMessage(Messages::Message* msg);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEITEMSUBITEM(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00654F30
int ScriptCommand::REMOVEITEMSUBITEM(int, int)
{
    unsigned int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return -639;
    CCItem* item = (CCItem*)((CClientExoApp*)g_clientExoApp)->GetItemById(itemId);
    if (item != 0) {
        DetachRuneFromItemMessage msg;
        msg.runeId = rune;
        item->HandleMessage_DetachRuneFromItemMessage(&msg);
    }
    return 0;
}
