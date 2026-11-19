namespace std {
template<class T> class list {
public:
    int pad[5];
    void* front();
};
}

class CurrentActionQueue {
public:
    char pad0[0xc];
    std::list<unsigned int> subActions;
    void ReleaseSubActions();
};

class Commands {
public:
    void End(class CCObject* obj, int cmd, int p1, int p2);
};

class ClientExoApp {
public:
    char pad0[0x1ac];
    Commands* commands;
};

extern ClientExoApp* g_clientExoApp;

struct CCCommand {
    int pad0;
    unsigned char b4;
    char pad1[7];
    int kind;
};

class CCObject {
public:
    int GetCurrentCommand();
    char pad0[0x2dc];
    CurrentActionQueue* currentActionQueue;
    void ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4);
};

// FUNCTION: 0x0073C730
void CCObject::ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4)
{
    int cmd = GetCurrentCommand();
    if (cmd != 0 && (((CCCommand*)cmd)->kind == 0 ||
        (((CCCommand*)cmd)->kind == 1 && (p2 == 1 || p4 != 0))))
    {
        CurrentActionQueue* q = currentActionQueue;
        int* head = (int*)q->subActions.front();
        if (*head == 0 || p3 == 1 || (p3 == 0 && ((CCCommand*)*head)->b4 == 0))
        {
            currentActionQueue->ReleaseSubActions();
            g_clientExoApp->commands->End(this, cmd, p1, p2);
        }
    }
}
