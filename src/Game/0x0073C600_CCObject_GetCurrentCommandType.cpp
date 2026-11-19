// Candidate for 0x0073C600 CCObject::GetCurrentCommandType.

class CurrentAction {
public:
    short pad0;
    unsigned char commandType;
};

class CurrentActionQueue {
public:
    CurrentAction* current;
};

class CCObject {
public:
    int pad0[0xB7];
    CurrentActionQueue* currentActionQueue;
    int GetCurrentCommandType();
};

// FUNCTION: 0x0073C600
int CCObject::GetCurrentCommandType()
{
    CurrentAction* cur = currentActionQueue->current;
    if (cur != 0) {
        return cur->commandType;
    }
    return 0;
}
