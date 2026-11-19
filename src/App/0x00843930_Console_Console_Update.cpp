namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    bool empty();
    int pad[4];
};
class wstring {
public:
    int pad[7];
};
}

namespace Console {
class Console {
public:
    int pad0[0x38 / 4];
    int unk38;
    int pad1[(0x4C - 0x3C) / 4];
    int unk4C;
    int pad2[(0x58 - 0x50) / 4];
    std::vector<void*> unk58;
    int pad3[(0xAC - 0x68) / 4];
    std::vector<std::wstring> unkAC;
    int pad4[(0xEC - 0xBC) / 4];
    unsigned char unkEC;
    unsigned char pad5[0x118 - 0xED];
    int unk118[8];
    unsigned char unk138;
    void PrintQueuedLines();
    void EchoInput();
    void DrawStrings();
    void ExpireStrings();
    void Update();
};
}

// FUNCTION: 0x00843930
void Console::Console::Update()
{
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    if (unk138 == 0) {
        if (unkAC.empty() && unk38 == 0 && unk4C == 0) {
            if (unk58.empty() && unkEC == 0) return;
        }
        PrintQueuedLines();
        EchoInput();
        DrawStrings();
        ExpireStrings();
    }
}
