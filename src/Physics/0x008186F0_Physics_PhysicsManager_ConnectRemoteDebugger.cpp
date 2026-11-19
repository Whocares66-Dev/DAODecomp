namespace Physics {
class PhysicsManager {
public:
    void ConnectRemoteDebugger();
};
}

class NxRemoteDebugger {
public:
    virtual void Connect(const char* host, int port, int timeout);
};

class NxFoundation {
public:
    virtual void unk0();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual NxRemoteDebugger* unk18();
};

__declspec(dllimport) NxFoundation* __cdecl NxGetFoundationSDK();

// FUNCTION: 0x008186F0
void Physics::PhysicsManager::ConnectRemoteDebugger() {
    NxFoundation* foundation = NxGetFoundationSDK();
    NxRemoteDebugger* debugger = foundation->unk18();
    debugger->Connect("localhost", 0x1531, -1);
}
