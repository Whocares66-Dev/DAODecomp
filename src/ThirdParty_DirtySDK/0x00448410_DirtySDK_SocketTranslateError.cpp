#include "DirtySDK/Socket.h"

namespace DirtySDK {

// FUNCTION: 0x00448410
static int SocketTranslateError(int result, int err) {
    if (result < 0) {
        if (err == 0x2733 || err == 0x3e5) {
            result = 0;
        } else if (err == 0x2743 || err == 0x2751) {
            result = -5;
        } else if (err == 0x2749) {
            result = -2;
        } else if (err == 0x274d) {
            result = -6;
        } else if (err == 0x2726) {
            result = -11;
        } else if (err == 0x2746) {
            result = -13;
        } else {
            result = -7;
        }
    }
    return result;
}

int SocketConnect(SocketRec* sock, const sockaddr* name, int nameLength) {
    return SocketTranslateError((int)sock, nameLength);
}

}
