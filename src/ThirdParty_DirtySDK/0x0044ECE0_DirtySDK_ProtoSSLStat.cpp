namespace DirtySDK {
struct ProtoSSLRef { void* socket; char pad[0x118]; int state; };
int SocketInfo(void*, int, int, void*, int);
// FUNCTION: 0x0044ECE0
int ProtoSSLStat(ProtoSSLRef* ref, int select, void* buffer, int length) {
    int result = -1;
    if (select == 'sock') {
        if (buffer && length == 4) {
            *(void**)buffer = ref->socket;
            return 0;
        }
        return -1;
    }
    if (ref->socket) {
        result = SocketInfo(ref->socket, select, 0, buffer, length);
        if (select == 'stat') {
            int state = ref->state;
            if (state >= 0x1000) result = -1;
            if (state == 1 || (result > 0 && state != 0x1f && state != 0x1e)) result = 0;
        }
    }
    return result;
}
}
