namespace DirtySDK {
struct ProtoAriesRef;
struct TelemApiRef {
    ProtoAriesRef* proto;
    char pad4[0x8c];
    int active;
    char pad94[0x420];
    int updateFlag;
};
void TelemApiUpdate(TelemApiRef*);
int ProtoAriesClose(ProtoAriesRef*);
void ProtoAriesDestroy(void**);
// FUNCTION: 0x00445C70
void TelemApiStop(TelemApiRef* ref) {
    ref->updateFlag = 0;
    TelemApiUpdate(ref);
    ref->active = 0;
    if (ref->proto != 0) {
        ProtoAriesClose(ref->proto);
        ProtoAriesDestroy((void**)ref->proto);
        ref->proto = 0;
    }
}
}

