// Candidate for 0x0073D000 CCObject::QueueNewCommand.

class Command {
public:
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    void SetType(unsigned char t);
};

class CommandPool {
public:
    Command* New();
};

class CommandHolder {
public:
    int pad0[0x1b];
    CommandPool* pool;
};

class ClientExoApp {
public:
    int pad0[0x6b];
    CommandHolder* holder;
};

extern ClientExoApp* g_clientExoApp;

class CCObject {
public:
    void QueueCommand(Command* cmd, int a, int b);
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
};

// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7)
{
    Command* cmd = g_clientExoApp->holder->pool->New();
    cmd->SetType(type);
    cmd->unk4 = a2;
    cmd->unkC = a4;
    cmd->unk8 = a7;
    cmd->unk10 = a5;
    QueueCommand(cmd, a3, a6);
    return 1;
}
