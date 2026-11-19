// Candidate for 0x00674A90 CommandPool::AllocateCommand.
#include <new>

struct Command {
    Command();
};

struct CommandPool {
    int unk0;
    int pad1[0x11];
    void* TakeFreeCommand();
    void* AllocateCommand();
};

// FUNCTION: 0x00674A90
void* CommandPool::AllocateCommand()
{
    Command* c = (Command*)TakeFreeCommand();
    if (c != 0) {
        new (c) Command();
    }
    return c;
}
