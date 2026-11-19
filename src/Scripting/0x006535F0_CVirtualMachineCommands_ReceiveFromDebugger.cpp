class CNetLayer;

struct CClientExoApp {
    char pad0[0xc8];
    CNetLayer* netLayer;
};

extern CClientExoApp* g_clientExoApp;

typedef int (__thiscall *ReceiveTcpSocketFn)(CNetLayer*, int*, void*, void*);

class CVirtualMachineCommands {
public:
    virtual int ReceiveFromDebugger(void* buffer, void* length);
};

// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(void* buffer, void* length)
{
    int local = 0;
    CNetLayer* net = g_clientExoApp->netLayer;
    int result = ((ReceiveTcpSocketFn)((void**)*(void**)net)[0x11c / 4])(net, &local, buffer, length);
    if (result != 0 && result != 1) {
        *(int*)length = 4;
        **(char**)buffer = 0x44;
        (*(char**)buffer)[1] = 0x30;
        (*(char**)buffer)[2] = 0x58;
        (*(char**)buffer)[3] = 0x65;
        result = 1;
    }
    return result;
}
