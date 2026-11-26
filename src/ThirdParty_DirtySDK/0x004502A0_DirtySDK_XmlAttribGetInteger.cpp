#include "DirtySDK/Xml.h"

namespace DirtySDK {

// Check 0x0044F990 alongside 0x004502A0 to see why XmlAttribValue got eax/stack instead of ecx/eax
static const unsigned char* XmlAttribValue(const unsigned char* xml, const unsigned char* name) {
    const unsigned char* res = 0;
    if (xml != 0 && *xml == '<') {
        while (*xml != 0 && *xml > ' ') {
            ++xml;
        }
        for (;;) {
            while (*xml != 0 && *xml <= ' ') {
                ++xml;
            }
            int i = 0;
            while (xml[i] != 0 && xml[i] == name[i]) {
                ++i;
            }
            if (name[i] == 0) {
                xml += i;
                while (*xml != 0 && *xml <= ' ') {
                    ++xml;
                }
                if (*xml == '=') {
                    ++xml;
                    while (*xml != 0 && *xml <= ' ') {
                        ++xml;
                    }
                    res = xml;
                    break;
                }
            }
            while (*xml != 0 && *xml != '>' && *xml != '=') {
                ++xml;
            }
            if (*xml != '=') {
                break;
            }
            ++xml;
            while (*xml != 0 && *xml <= ' ') {
                ++xml;
            }
            if (*xml == '"' || *xml == '\'') {
                unsigned char quote = *xml++;
                while (*xml != 0 && *xml != quote) {
                    ++xml;
                }
                if (*xml == quote) {
                    ++xml;
                }
            } else {
                while (*xml != 0 && *xml <= ' ') {
                    ++xml;
                }
            }
        }
    }
    return res;
}

// FUNCTION: 0x004502A0
int __cdecl XmlAttribGetInteger(const char* xml, const char* name, int fallback) {
    int sign = 1;
    const unsigned char* p = XmlAttribValue((const unsigned char*)xml, (const unsigned char*)name);
    if (p == 0) {
        return fallback;
    }
    while (*p != 0 && *p <= ' ') {
        ++p;
    }
    if (*p == '"' || *p == '\'') {
        ++p;
    }
    if (*p == '+') {
        ++p;
    }
    if (*p == '-') {
        sign = -1;
        ++p;
    }
    int value = 0;
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p++ & 15);
    }
    if ((p[0] | 32) == 't' && (p[1] | 32) == 'r' && (p[2] | 32) == 'u' && (p[3] | 32) == 'e') {
        sign = 1;
        value = 1;
    }
    if ((p[0] | 32) == 'f' && (p[1] | 32) == 'a' && (p[2] | 32) == 'l' && (p[3] | 32) == 's' && (p[4] | 32) == 'e') {
        sign = 1;
        value = 0;
    }
    return value * sign;
}

}
