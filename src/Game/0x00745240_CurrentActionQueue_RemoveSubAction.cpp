// Candidate for 0x00745240 CurrentActionQueue::RemoveSubAction. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
struct List {
    void ListRemoveValue(const unsigned int* value);
};
}

class CurrentActionQueue {
public:
    int command;
    unsigned char clearedWhileRunning;
    int running;
    Core::List subActions;
    void RemoveSubAction(void* command);
};

// FUNCTION: 0x00745240
void CurrentActionQueue::RemoveSubAction(void* command)
{
    subActions.ListRemoveValue((const unsigned int*)&command);
}
