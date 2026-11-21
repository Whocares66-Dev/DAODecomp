// Candidate for 0x0073D320 CCObject::StepCommands.

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
class ostreamStub {
public:
    int pad[1];
    ostreamStub& operator<<(const char* text);
    ostreamStub& operator<<(unsigned long value);
    wstring GetStr();
};
class strStub {
public:
    int pad[1];
    wstring GetStr();
};
class stringstream {
public:
    ostreamStub os0;
    int pad0;
    strStub s8;
    int pad1[0x1f];
    stringstream();
    ~stringstream();
};
}

class ObjectTimer {
public:
    int pad0[2];
    int deltaMilliseconds;
};

class CurrentAction;
class CurrentActionQueue {
public:
    CurrentAction* current;
    int pad0[4];
    int unk14;
};

class CurrentAction {
public:
    short pad0;
    unsigned char commandType;
};

class CCObject {
public:
    char pad0[0x2B8];
    ObjectTimer* objectTimer;
    char pad1[0x2C5 - 0x2BC];
    unsigned char active;
    char pad2[0x2D4 - 0x2C6];
    int unk2D4;
    char pad3[0x2DC - 0x2D8];
    CurrentActionQueue* currentActionQueue;

    int GetCurrentCommandType();
    void ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4);
    void StartNextCommand();
    int RunCurrentCommand(int a, int b, int c);
    void DebugTraceByTag(int a, void* tagWstring, const std::wstring& c);
    void StepCommands(int p1, int p2);
};

int CCObject::GetCurrentCommandType()
{
    CurrentAction* cur = currentActionQueue->current;
    if (cur != 0) {
        return cur->commandType;
    }
    return 0;
}

// FUNCTION: 0x0073D320
void CCObject::StepCommands(int p1, int p2)
{
    if (!active) return;
    if (currentActionQueue->unk14 == 0) {
        if (GetCurrentCommandType() != 0) ClearCurrentCommand(1, 1, 1, 0);
        if (unk2D4 == 0) return;
        StartNextCommand();
    }
    int dt = objectTimer->deltaMilliseconds;
    int r = RunCurrentCommand(p1, p2, dt);
    if (r != 1 && r != 0) {
        std::stringstream ss;
        int t = GetCurrentCommandType();
        ss.os0 << "Action Failed, Clearing Current Command: " << (unsigned long)t;
        DebugTraceByTag(0x20, &pad0[0xB8], ss.os0.GetStr());
        ClearCurrentCommand(r, 1, 1, 0);
    }
}

