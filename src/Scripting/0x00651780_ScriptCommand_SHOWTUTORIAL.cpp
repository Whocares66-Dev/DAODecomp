class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SHOWTUTORIAL(int, int);
};

// FUNCTION: 0x00651780
int ScriptCommand::SHOWTUTORIAL(int, int)
{
    int value = 0;
    int r = g_pVirtualMachine->StackPopInteger(&value);
    return (r != 0) ? 0 : -639;
}
