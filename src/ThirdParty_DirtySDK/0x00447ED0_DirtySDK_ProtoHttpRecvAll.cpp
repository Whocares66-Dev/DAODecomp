namespace DirtySDK {
struct ProtoHttpRef { char pad0[0x30]; int recvd; };
int ProtoHttpRecv(ProtoHttpRef* ref, char* buf, int minSize, int maxSize);

// Reads the whole response into a buffer through ProtoHttpRecv and NUL-terminates it; -5 when the buffer is full.
// FUNCTION: 0x00447ED0
int ProtoHttpRecvAll(ProtoHttpRef* ref, char* buf, int bufSize) {
    int r;
    int last = bufSize + -1;
    while ((r = ProtoHttpRecv(ref, buf + ref->recvd, 1, last - ref->recvd)) > 0) {
        ref->recvd += r;
        if (ref->recvd == last) return -5;
    }
    if (r == -1) {
        buf[ref->recvd] = 0;
        return ref->recvd;
    }
    if (r >= 0 || r == -3) r = 0;
    return r;
}
}
