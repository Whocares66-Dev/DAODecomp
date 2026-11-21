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
    void* Data();
    int Size();
    Resources& operator=(const Resources& other);
};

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
    std::wstring name;                     // +0x220
    void* resourceHandle;                  // +0x23C

    bool ParseHeader(void* resource);
};

// FUNCTION: 0x00A2CF10
bool CVirtualMachineScript::ParseHeader(void* resource)
{
    Resources* res = (Resources*)resource;
    int size;
    char* data;
    data = (char*)res->Data();
    size = res->Size();
    int zero = 0;
    if (data == (char*)zero || size < 0xd)
        return false;
    if (data[0] != 'N' || data[1] != 'C' || data[2] != 'S' || data[3] != ' ' ||
        data[4] != 'V' || data[6] != '.')
        return false;
    int version = 0;
    if (data[5] >= '1' && data[5] <= '9') version = (data[5] - '0') * 10;
    if (data[7] >= '1' && data[7] <= '9') version += data[7] - '0';
    if (version == 10 || data[8] == 'B') {
        savedStack = (CVirtualMachineStack*)zero;
        savedSp = zero;
        startAddress = 0xd;
        unk214 = zero;
        ((Resources*)&resourceHandle)->operator=(*res);
        code = (unsigned char*)(data + 0xd);
        codeSize = size + 0xd;
        return true;
    }
    return false;
}

