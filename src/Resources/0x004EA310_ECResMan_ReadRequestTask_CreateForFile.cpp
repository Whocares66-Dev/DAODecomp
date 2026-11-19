namespace Stub {
int __cdecl ReturnMaxInt();
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace ECResMan {
class TaskPool {
public:
    void* NewReadRequestTask();
};

class ReadRequestTask {
public:
    void Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    static TaskPool s_taskPool;
    int unk0;
    int unk4;
    int pad8[4];
    void* unk18;
    int pad1C[7];
    int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    int unk44;
    static void* CreateForFile(void* file, int a, int b, int c);
};
}

// FUNCTION: 0x004EA310
void* ECResMan::ReadRequestTask::CreateForFile(void* file, int a, int b, int c)
{
    ReadRequestTask* self = (ReadRequestTask*)s_taskPool.NewReadRequestTask();
    if (self != 0) {
        self->Init(file, a, b, c, ECMemory::GetCurrentPoolId(), Stub::ReturnMaxInt());
    }
    return self;
}
