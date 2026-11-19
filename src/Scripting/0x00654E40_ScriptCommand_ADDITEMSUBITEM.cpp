#include <windows.h>

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static int s_instanceCount;
};
class GameMessage : public Message {
public:
};
}

class AttachRuneToItemMessage : public Messages::GameMessage {
public:
    AttachRuneToItemMessage() {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    unsigned int slotIndex;
    unsigned int runeItemId;
};

class CCItem {
public:
    void HandleMessage_AttachRuneToItemMessage(Messages::Message* msg);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADDITEMSUBITEM(int, int);
};

// FUNCTION: 0x00654E40
int ScriptCommand::ADDITEMSUBITEM(int, int)
{
    int obj;
    int obj2;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&obj2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        AttachRuneToItemMessage msg;
        msg.runeItemId = val;
        msg.slotIndex = obj2;
        item->HandleMessage_AttachRuneToItemMessage(&msg);
    }
    return 0;
}
