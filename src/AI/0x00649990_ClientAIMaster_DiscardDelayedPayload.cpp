class CVirtualMachine {
public:
    void DeleteScript(void* script);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientAIMaster {
public:
    void DiscardDelayedPayload(int kind, void* payload);
};

// FUNCTION: 0x00649990
void ClientAIMaster::DiscardDelayedPayload(int kind, void* payload)
{
    if (payload) {
        switch (kind) {
        case 1:
            g_VirtualMachine->DeleteScript(payload);
            break;
        }
    }
}
