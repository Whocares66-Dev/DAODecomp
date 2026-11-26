#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {
unsigned char* TagFieldReserve(unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned char DAT_00ae5b40[];
extern int g_tagFieldSeparatorEnabled;
extern unsigned char g_tagFieldSeparator;

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444640_DirtySDK_TagFieldSetBinary.cpp
// FUNCTION: 0x00444640
int TagFieldSetBinary(unsigned int tag, unsigned int ignored, unsigned int separator,
                      unsigned char* bytes, int count) {
    unsigned int savedBytes = (unsigned int)bytes;
    if (count < 0) return -1;
    unsigned char* out = TagFieldReserve(tag, ignored, separator, count * 2 + 1);
    if (out == 0) return -1;
    *out++ = '$';
    while (count > 0) {
        *out++ = DAT_00ae5b40[*(unsigned char*)savedBytes >> 4];
        *out++ = DAT_00ae5b40[*(unsigned char*)savedBytes & 0xf];
        ++savedBytes;
        --count;
    }
    if (g_tagFieldSeparatorEnabled && separator) *out++ = g_tagFieldSeparator;
    *out = 0;
    return (int)out - (int)tag;
}
}

// From src/ThirdParty_DirtySDK/0x00446A30_DirtySDK_ProtoHttpUrlParse.cpp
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
