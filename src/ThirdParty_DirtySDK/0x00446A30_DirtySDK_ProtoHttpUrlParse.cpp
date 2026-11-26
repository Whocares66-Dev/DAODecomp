#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

// FUNCTION: 0x00446A30
static const char* ProtoHttpUrlParse(const char* url, char* scheme, int schemeSize, char* host, int hostSize, int* port) {
    while (*url != '\0' && *url <= ' ') {
        url++;
    }
    *scheme = '\0';
    const char* s;
    for (s = url; *s >= 'a' && *s <= 'z'; s++)
        ;
    if (*s == ':' && (s - url) < schemeSize) {
        int i;
        for (i = 0; url[i] != ':'; i++) {
            scheme[i] = url[i];
        }
        url += i + 1;
        scheme[i] = '\0';
    }
    while (*url != '\0' && *url <= ' ') {
        url++;
    }
    if (url[0] == '/' && url[1] == '/') {
        url += 2;
    }
    int i;
    for (i = 0; i < hostSize - 1; i++) {
        if (*url <= ' ' || *url == '/' || *url == '?' || *url == ':') {
            break;
        }
        host[i] = *url++;
    }
    host[i] = '\0';
    int p = 0;
    if (*url == ':') {
        for (url++; *url >= '0' && *url <= '9'; url++) {
            p = (p * 10) + (*url & 0xf);
        }
    }
    *port = p;
    while (*url != '\0' && *url <= ' ') {
        url++;
    }
    return url;
}

int ProtoHttpGet(ProtoHttpRef* ref, const char* url, int head) {
    char scheme[16];
    char host[256];
    int port;
    const char* r = ProtoHttpUrlParse(url, scheme, sizeof(scheme), host, sizeof(host), &port);
    return r ? port + head : 0;
}

}
