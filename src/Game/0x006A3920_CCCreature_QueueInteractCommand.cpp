// Candidate for 0x006A3920 CCCreature::QueueInteractCommand.

// Isolate the standalone headers' incompatible auxiliary declarations.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"
#undef vector
#undef Command
#pragma push_macro("small")
#undef small
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"
#undef CDataArrays
#pragma pop_macro("small")

class AIMaster {
public:
    char pad0[0x6C];
    CommandPool* commandHandler;   // 0x6C
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;            // 0x1AC
};

extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);


class CDataArrays {
public:
    CDataArrays();
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
    void SetFlag(int index, int value);
    char pad0[0x20];
};

class CCObject {
public:
    void AddCommand(Command* cmd, int a, int b);
};

class CCCreature : public CCObject {
public:
    char pad0[0xC74];
    int field_C74;                 // 0xC74
    int field_C78;                 // 0xC78
    int field_C7C;                 // 0xC7C
    bool field_C80;                // 0xC80

    void QueueInteractCommand(int otherId, bool initiator, bool skipReposition);
};

// FUNCTION: 0x006A3920
void CCCreature::QueueInteractCommand(int otherId, bool initiator, bool skipReposition)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    CommandPool* pool = ai->commandHandler;
    if (pool != 0)
    {
        CDataArrays* arr = new CDataArrays();
        arr->SetObject(0, otherId);
        arr->SetInteger(0, field_C74);
        arr->SetInteger(1, field_C78);
        arr->SetInteger(2, field_C7C);
        arr->SetFlag(2, initiator);
        arr->SetFlag(4, field_C80);
        arr->SetFlag(1, skipReposition);
        Command* cmd = reinterpret_cast<Command*>(pool->New());
        cmd->SetType(0x25);
        cmd->data = reinterpret_cast<CommandHeaderDataArrays*>(arr);
        AddCommand(cmd, 1, -1);
    }
}
