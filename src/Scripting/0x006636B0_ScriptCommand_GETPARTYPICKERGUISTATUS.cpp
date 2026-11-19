#include <windows.h>

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

struct PartyBase { int pad[0x1d]; };

class CCParty : public PartyBase, public SmartData::Attribute {
public:
};

class CClientExoApp {
public:
    CCParty& GetParty();
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPARTYPICKERGUISTATUS(int, int);
};

// FUNCTION: 0x006636B0
int ScriptCommand::GETPARTYPICKERGUISTATUS(int, int)
{
    unsigned int v = g_clientExoApp->GetParty().Get();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : -638;
}
