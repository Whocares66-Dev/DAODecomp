namespace DirtySDK {
extern int* g_protoUpnp;
void __cdecl ProtoHttpDestroy(int);
void __cdecl ProtoUdpDestroy(void*);
void __cdecl NetConnIdleDel(void*, void*);
void ProtoUpnpIdle();
}
namespace FESL { void __cdecl Free(void*, unsigned int, unsigned int); }
namespace DirtySDK {
// FUNCTION: 0x0044B7D0
void ProtoUpnpDestroy(int* state) {
    --state[0];
    if (state[0] <= 0) {
        ProtoHttpDestroy(state[3]);
        ProtoUdpDestroy((void*)state[2]);
        NetConnIdleDel((void*)ProtoUpnpIdle, state);
        FESL::Free(state, 0x70757070, (unsigned int)state[1]);
        g_protoUpnp = 0;
    }
}
}
