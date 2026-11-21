struct ClockVtable {
    void* unk0;
    void* unk4;
    unsigned (__thiscall *unk8)(void*);
};

extern struct {
    ClockVtable* unk0;
} DAT_00BF1DD4;

namespace DirtySDK {
    struct ProtoAriesRef;
    struct ProtoAries;

    int ProtoAriesConnect(ProtoAriesRef*, const char* host, unsigned ip, int port);
    void ProtoAriesSecure(ProtoAries*, int enabled);
}

static __forceinline int Connect(unsigned short port, unsigned ip, DirtySDK::ProtoAriesRef* session) {
    return DirtySDK::ProtoAriesConnect(session, "fesl.ea.com", ip, port);
}

struct FeslAddress {
    int unk0;
    unsigned ip;
    unsigned short port;
};

struct FeslContext {
    int unk0;
    int unk4;
    DirtySDK::ProtoAriesRef* proto;
    unsigned connectTime;

    int FUN_00426B10(FeslAddress* address, bool secure);
};

// Starts the Aries connection and enables security if requested.
// FUNCTION: 0x00426B10
int FeslContext::FUN_00426B10(FeslAddress* __restrict address, bool secure) {
    if (!proto) {
        return -202;
    }

    FeslContext* __restrict state = this;
    unsigned now = DAT_00BF1DD4.unk0->unk8(&DAT_00BF1DD4);
    DirtySDK::ProtoAriesRef* session = state->proto;
    state->connectTime = now;
    unsigned short port = address->port;
    int result = Connect(port, address->ip, session);
    if (secure) {
        DirtySDK::ProtoAriesSecure(reinterpret_cast<DirtySDK::ProtoAries*>(proto), 1);
    }
    return result;
}
