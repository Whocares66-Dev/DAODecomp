namespace DirtySDK {
struct ProtoHttpRef { void* ssl; char pad04[0x14]; int state; char pad1c[8]; int postSize; char pad28[0x10]; int limit; char pad3c[0x1c]; unsigned timeout; unsigned deadline; };
int ProtoHttpAppendChunk(const char*, int);
int ProtoSSLSend(void*, const char*, int);
unsigned NetTick();
// FUNCTION: 0x004473F0
int ProtoHttpSend(ProtoHttpRef* ref, const char* data, int size) {
    if (ref->postSize >= 0 || ref->state != 2) {
        if (ref->state < 3) return 0;
        if (ref->state != 3) return -1;
    }
    if (size > ref->limit) size = ref->limit;
    if (ref->postSize < 0) return ProtoHttpAppendChunk(data, size);
    int result = ProtoSSLSend(ref->ssl, data, size);
    if (result > 0) ref->deadline = NetTick() + ref->timeout;
    else if (result < 0) ref->state = 7;
    return result;
}
}
