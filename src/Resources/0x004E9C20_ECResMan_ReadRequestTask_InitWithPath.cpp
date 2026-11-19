namespace std {
class wstring {
public:
    void operator=(void* other);
};
}

namespace ECResMan {
class ReadRequestTask {
public:
    void InitWithPath(void* path, int a1, int a2, int a3, unsigned int a4, unsigned int a5);
    int unk0;
    int unk4;
    int pad8[4];
    int unk18;
    int pad1C[7];
    int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    int unk44;
};
}

// FUNCTION: 0x004E9C20
void ECResMan::ReadRequestTask::InitWithPath(void* path, int a1, int a2, int a3, unsigned int a4, unsigned int a5)
{
    unk18 = 0;
    ((std::wstring*)&pad1C)->operator=(path);
    unk38 = a3;
    unk3C = a4;
    unk40 = a5;
    unk44 = a2;
    unk4 = a1;
}
