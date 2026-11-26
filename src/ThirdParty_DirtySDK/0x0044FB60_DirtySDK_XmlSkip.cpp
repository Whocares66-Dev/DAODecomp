#include <intrin.h>
#include "DirtySDK/Xml.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace DirtySDK {

static int XmlIsCDataStart(const unsigned char* pXml, unsigned char** ppOut) {
    static const char strCDataStart[] = "<![CDATA[";
    int i;
    for (i = 0; i < 9; ++i) {
        if ((char)pXml[i] != strCDataStart[i]) {
            return 0;
        }
    }
    if (ppOut != 0) {
        *ppOut = (unsigned char*)(pXml + 9);
    }
    return 1;
}

static int XmlIsCDataEnd(const unsigned char* pXml, unsigned char** ppOut) {
    static const char strCDataEnd[] = "]]>";
    int i;
    for (i = 0; i < 3; ++i) {
        if ((char)pXml[i] != strCDataEnd[i]) {
            return 0;
        }
    }
    if (ppOut != 0) {
        *ppOut = (unsigned char*)(pXml + 3);
    }
    return 1;
}

// FUNCTION: 0x0044FB60
unsigned char* __cdecl XmlSkip(unsigned char* p) {
    if (p == 0 || *p != '<') {
        return 0;
    }
    if (p[1] == '?') {
        for (p += 2; *p != 0 && *p != '?' && p[1] != '>'; ++p) {
        }
        if (*p == 0) {
            return 0;
        }
        p += 2;
    } else if (p[1] == '!') {
        ++p;
        int depth = 1;
        while (*p != 0 && depth > 0) {
            if (*p == '>') {
                --depth;
            } else if (*p == '<') {
                ++depth;
            }
            ++p;
        }
    } else {
        int depth = 1;
        ++p;
        do {
            if (*p == 0) {
                return 0;
            }
            if (*p == '<') {
                if (XmlIsCDataStart(p, &p)) {
                    while (*p != ']' || !XmlIsCDataEnd(p, &p)) {
                        ++p;
                    }
                } else if (p[0] == '<' && p[1] == '!') {
                    p = XmlSkip(p);
                    if (p == 0) {
                        return 0;
                    }
                } else {
                    ++p;
                    depth += (*p == '/') ? -1 : 1;
                    _ReadWriteBarrier();
                    while (*p != 0 && *p != '>') {
                        ++p;
                    }
                    if (p[-1] == '/') {
                        --p;
                    } else if (*p == '>') {
                        ++p;
                    }
                }
            } else if (p[0] == '/' && p[1] == '>') {
                --depth;
                p += 2;
            } else {
                ++p;
            }
        } while (depth > 0);
    }
    while (*p != 0 && *p <= ' ') {
        ++p;
    }
    if (*p == 0) {
        return 0;
    }
    return p;
}

}
