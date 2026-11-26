#include <windows.h>

namespace DirtySDK {
struct NetCrit { DWORD owner; int count; LONG flag; CRITICAL_SECTION section; };
extern NetCrit g_netCrit;

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444AA0_DirtySDK_NetCritEnter.cpp
// FUNCTION: 0x00444AA0
void NetCritEnter(NetCrit* crit) {
    void (WINAPI *enter)(LPCRITICAL_SECTION) = EnterCriticalSection;
    LONG (WINAPI *exchange)(LONG volatile*, LONG) = InterlockedExchange;
    NetCrit* lock = crit ? crit : &g_netCrit;
    for (;;) {
        NetCrit* current = crit ? crit : &g_netCrit;
        if (current->owner == GetCurrentThreadId()) {
            ++current->count;
            return;
        }
        if (exchange(&current->flag, 1) == 0) {
            enter(&current->section);
            current->owner = GetCurrentThreadId();
            ++current->count;
            return;
        }
        enter(&lock->section);
        if (exchange(&lock->flag, 1) == 0) {
            DWORD id = GetCurrentThreadId();
            ++lock->count;
            lock->owner = id;
            return;
        }
        LeaveCriticalSection(&lock->section);
        Sleep(1);
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044F990_DirtySDK_XmlAttribValue.cpp
// FUNCTION: 0x0044F990
static const unsigned char* XmlAttribValue(const unsigned char* xml, const unsigned char* name) {
    const unsigned char* result = 0;
    if (xml != 0 && *xml == '<') {
        while (*xml != 0 && *xml > ' ') {
            ++xml;
        }
        for (;;) {
            while (*xml != 0 && *xml <= ' ') {
                ++xml;
            }
            int i;
            for (i = 0; xml[i] != 0 && xml[i] == name[i]; ++i) {
            }
            if (name[i] == 0) {
                xml += i;
                while (*xml != 0 && *xml <= ' ') {
                    ++xml;
                }
                if (*xml == '=') {
                    result = xml + 1;
                    while (*result != 0 && *result <= ' ') {
                        ++result;
                    }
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
    return result;
}

int __cdecl XmlAttribGetString(const unsigned char* xml, const unsigned char* name, unsigned char* out, int size, const unsigned char* fallback) {
    if (out == 0 || size < 1) {
        return -1;
    }
    const unsigned char* value = XmlAttribValue(xml, name);
    if (value == 0) {
        if (fallback == 0) {
            return -1;
        }
        int i = 1;
        if (i < size) {
            do {
                if (*fallback == 0) break;
                *out++ = *fallback++;
                ++i;
            } while (i < size);
        }
        *out = 0;
        return i - 1;
    }
    while (*value != 0 && *value <= ' ') {
        ++value;
    }
    unsigned char quote = *value;
    if (quote == '"' || quote == '\'') {
        ++value;
    } else {
        quote = 0;
    }
    int i = 1;
    if (i < size) {
        do {
            unsigned char ch = *value;
            if (ch == quote || ch == 0 || ch == '>') break;
            *out++ = ch;
            ++value;
            ++i;
        } while (i < size);
    }
    *out = 0;
    return i - 1;
}

int __cdecl XmlAttribGetInteger(const unsigned char* xml, const unsigned char* name, int fallback) {
    int sign = 1;
    const unsigned char* p = XmlAttribValue(xml, name);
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
        value = 1;
        sign = 1;
    }
    if ((p[0] | 32) == 'f' && (p[1] | 32) == 'a' && (p[2] | 32) == 'l' && (p[3] | 32) == 's' && (p[4] | 32) == 'e') {
        value = 0;
        sign = 1;
    }
    return value * sign;
}

}
