// Candidate for 0x00A34950 CNetLayer::Shutdown.

class CClientExoApp;
class CNetLayerInternal {
public:
    ~CNetLayerInternal();
};

class CNetLayerBufferPool {
public:
    ~CNetLayerBufferPool() throw();
};

class CNetLayerWindow {
public:
    void ReleaseAllFrames();
    int pad0[0x950 / 4];
};

namespace ECMemory {
    void __cdecl operator_delete(void* p);
}

class CNetLayer {
public:
    virtual ~CNetLayer();
    virtual int Initialize(void* owner);
    virtual void vf08();
    virtual int Shutdown();
    virtual int OpenUdpSockets(int kind, int arg2, int arg3, int port);
    virtual int CloseUdpSockets(int kind);
    virtual int StartSession(void* sessionName, unsigned int maxPlayers);
    virtual int HasPlayerPassword();
    virtual void* GetPlayerPassword();
    virtual int SetPlayerPassword(void* password);
    virtual void* GetGameMasterPassword();
    virtual int SetGameMasterPassword(void* password);
    virtual int EndSession();

    CClientExoApp* owner;
    CNetLayerInternal* internal;
    int initialized;
    CNetLayerWindow windows[4];
    int pad0[(0x2950 - 0x2550) / 4];
    CNetLayerBufferPool* bufferPool;
    int pad1[(0x43114 - 0x2954) / 4];
    int sessionOpen;
};

// FUNCTION: 0x00A34950
int CNetLayer::Shutdown()
{
    if (initialized == 0)
        return 0;
    if (sessionOpen == 1)
        EndSession();
    CNetLayerWindow* w = windows;
    for (int i = 4; i != 0; --i) {
        w->ReleaseAllFrames();
        w++;
    }
    CNetLayerBufferPool* p = bufferPool;
    if (p != 0) {
        p->~CNetLayerBufferPool();
        ECMemory::operator_delete(p);
    }
    CNetLayerInternal* q = internal;
    if (q != 0) {
        q->~CNetLayerInternal();
        ECMemory::operator_delete(q);
    }
    initialized = 0;
    return 1;
}
