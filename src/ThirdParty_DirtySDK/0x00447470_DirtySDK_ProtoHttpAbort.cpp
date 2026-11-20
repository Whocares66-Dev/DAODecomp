#include <intrin.h>

namespace DirtySDK {
int ProtoSSLStat(int, unsigned int, int, int);
void ProtoSSLDisconnect(int);
void ProtoHttpResetRequest();

struct ProtoHttp {
    int ssl;
    char pad4[0xd67];
    bool connected;
};

// FUNCTION: 0x00447470
void ProtoHttpAbort(ProtoHttp* http) {
    int status = ProtoSSLStat(http->ssl, 0x73746174, 0, 0);
    if (status >= 0) {
        ProtoSSLDisconnect(http->ssl);
        http->connected = false;
    }
    ProtoHttpResetRequest();
    _ReadWriteBarrier();
}
}
