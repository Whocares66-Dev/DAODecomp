namespace std {
    class wstring {
    public:
        char pad[28];
        wstring();
        wstring(const wchar_t* s);
        ~wstring();
    };
}

namespace ECBase {
    class ECString {
    public:
        void Assign(const wchar_t* s);
    };
}

class ScriptOwner;

class Resources {
public:
    char pad[0x20];
    Resources();
    ~Resources();
};

class ScriptDebugger {
public:
    ScriptDebugger();
private:
    ScriptOwner* owner;
    int unk04;
    void* buf08;
    int unk0C;
    void* buf10;
    int unk14[8];
    int funcCount;
    int unk38;
    int* starts;
    int* ends;
    int unk44[23];
    std::wstring name;
    Resources res;
};

// FUNCTION: 0x00A3DCA0
ScriptDebugger::ScriptDebugger()
{
    buf08 = 0;
    unk0C = 0;
    buf10 = 0;
    unk14[0] = 0;
    unk14[1] = 0;
    unk14[2] = 0;
    unk14[3] = 0;
    unk14[4] = 0;
    unk14[5] = 0;
    unk14[6] = 0;
    unk14[7] = 0;
    funcCount = 0;
    unk38 = 0;
    starts = 0;
    ends = 0;
    unk44[1] = 0;
    unk44[0] = 0;
    unk44[2] = 0;
    unk44[3] = 0;
    unk44[4] = 0;
    unk44[5] = 0;
    unk44[6] = 0;
    unk44[7] = 0;
    unk44[8] = 0;
    unk44[9] = 0;
    unk44[10] = 0;
    unk44[11] = 0;
    unk44[12] = 0;
    unk44[13] = 0;
    ((ECBase::ECString*)&name)->Assign(L"");
    unk44[14] = 0;
    unk44[15] = 0;
    unk44[16] = 0;
    unk44[17] = 0;
    unk44[18] = 0;
    unk44[19] = 0;
    unk44[20] = 0;
    unk44[21] = 0;
    unk44[22] = 0;
}
