class CVirtualMachineStack;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];  // 0x1C bytes
};
}

class Resources {
public:
    int unk0;
    void Release();
    ~Resources() { Release(); }
};

class CVirtualMachineScript {
public:
    CVirtualMachineScript();
    CVirtualMachineStack* savedStack;      // +0x0
    int savedSp;                           // +0x4
    int startAddress;                      // +0x8
    int savedReturnDepth;                  // +0xC
    int savedReturnAddresses[128];         // +0x10
    int savedLevelBaseDepth;               // +0x210
    int unk214;                            // +0x214
    unsigned char* code;                   // +0x218
    int codeSize;                          // +0x21C
    std::wstring name;                     // +0x220
    Resources resourceHandle;              // +0x23C
    void Clear();
    ~CVirtualMachineScript();
};

// FUNCTION: 0x00A2FEF0
CVirtualMachineScript::~CVirtualMachineScript()
{
    Clear();
}
