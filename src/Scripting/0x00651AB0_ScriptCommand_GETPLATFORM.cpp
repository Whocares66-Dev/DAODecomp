class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPLATFORM(int, int);
};

// FUNCTION: 0x00651AB0
int ScriptCommand::GETPLATFORM(int, int)
{
    int r = g_pVirtualMachine->StackPushInteger(1);
    return (r != 0) ? 0 : -638;
}
