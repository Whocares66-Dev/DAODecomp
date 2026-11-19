// Candidate for 0x004E9BF0 ECResMan::ReadRequestTask::Init.

namespace ECResMan {
class ReadRequestTask {
public:
    void Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    int unk0;
    int unk4;
    int pad8[4];
    void* unk18;
    int pad1C[7];
    int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    int unk44;
};
}

// FUNCTION: 0x004E9BF0
void ECResMan::ReadRequestTask::Init(void* file, int a1, int a2, int a3, unsigned int a4, unsigned int a5)
{
    unk18 = file;
    unk38 = a3;
    unk3C = a4;
    unk40 = a5;
    unk44 = a2;
    unk4 = a1;
}
