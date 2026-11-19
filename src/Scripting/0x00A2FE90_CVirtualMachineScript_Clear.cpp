class CVirtualMachineStack {
public:
    void Clear();
};

class Resources {
public:
    void Release();
};

void operator delete(void* p);

class CVirtualMachineScript {
public:
    CVirtualMachineStack* savedStack;      // +0x0
    int savedSp;                           // +0x4
    int startAddress;                      // +0x8
    int savedReturnDepth;                  // +0xC
    int savedReturnAddresses[128];         // +0x10
    int savedLevelBaseDepth;               // +0x210
    int unk214;                            // +0x214
    unsigned char* code;                   // +0x218
    int codeSize;                          // +0x21C
    int namePad[7];                        // +0x220 (std::wstring name)
    void* resourceHandle;                  // +0x23C
    void Clear();
};

// FUNCTION: 0x00A2FE90
void CVirtualMachineScript::Clear()
{
    CVirtualMachineStack* stack = savedStack;
    if (stack != 0) {
        stack->Clear();
        ::operator delete(stack);
        savedStack = 0;
    }
    if (resourceHandle != 0) {
        ((Resources*)&resourceHandle)->Release();
    }
    code = 0;
    savedSp = 0;
    unk214 = 0;
    codeSize = 0;
    startAddress = 0xd;
}
