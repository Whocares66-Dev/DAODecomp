// Candidate for 0x00A2CE80 CVirtualMachineScript::CVirtualMachineScript.

class CVirtualMachineStack;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];  // 0x1C bytes
};
}

struct Stub {
    void* ClearDword_0x0();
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
    void* resourceHandle;                  // +0x23C
};

// FUNCTION: 0x00A2CE80
CVirtualMachineScript::CVirtualMachineScript()
{
    ((Stub*)&resourceHandle)->ClearDword_0x0();
    savedStack = 0;
    savedSp = 0;
    startAddress = 0;
    savedReturnDepth = 0;
    savedLevelBaseDepth = 0;
    for (int i = 0; i < 128; ++i)
        savedReturnAddresses[i] = -1;
    unk214 = 0;
    code = 0;
    codeSize = 0;
}
