struct Command {
    unsigned short sequence;
    __declspec(noinline) void SetSequence(unsigned short s);
};

void Command::SetSequence(unsigned short s) { sequence = s; }

struct CommandPool {
    int unk0;
    int pad1[0x11];
    unsigned short sequence;
    Command* AllocateCommand();
    Command* New();
};

// FUNCTION: 0x007468C0
Command* CommandPool::New()
{
    Command* cmd = ((CommandPool*)((char*)this + 4))->AllocateCommand();
    unsigned short seq = sequence;
    unsigned short use;
    if (seq > 0) {
        use = seq;
        sequence = seq + 1;
    } else {
        use = 1;
        sequence = use;
    }
    cmd->SetSequence(use);
    return cmd;
}
