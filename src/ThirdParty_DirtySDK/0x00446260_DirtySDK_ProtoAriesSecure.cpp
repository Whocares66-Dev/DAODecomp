namespace DirtySDK {
struct ProtoAries {
    int pad[0x94 / 4];
    unsigned short secure;
};

// FUNCTION: 0x00446260
void ProtoAriesSecure(ProtoAries* proto, int value) {
    proto->secure = value == 1;
}
}
