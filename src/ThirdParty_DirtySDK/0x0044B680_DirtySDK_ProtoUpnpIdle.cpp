namespace DirtySDK {
struct ProtoUpnp;
extern ProtoUpnp* g_protoUpnp;
void ProtoUpnpUpdate(ProtoUpnp*);

// FUNCTION: 0x0044B680
void ProtoUpnpIdle() {
    ProtoUpnpUpdate(g_protoUpnp);
}
}
