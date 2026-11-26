#include "DirtySDK/Xml.h"
#include <intrin.h>

// From src/ThirdParty_DirtySDK/0x0044FD00_DirtySDK_XmlFind.cpp
namespace DirtySDK
{
const char* XmlSkip(const char*);
// FUNCTION: 0x0044FD00
const char* XmlFind(const char* xml, const char* path)
{
    const char* result = 0;
    if (!xml || !*xml)
        return 0;
    if (!path || !*path)
        return 0;
    if (*path == '.' && *xml == '<') {
        ++path;
        ++xml;
    }
    if (xml)
        do {
            while (*xml != '<' && *xml)
                ++xml;
            if (*xml == '<' && xml[1] == '?') {
                xml = XmlSkip(xml);
                continue;
            }
            if (*xml == '<' && xml[1] == '!') {
                xml = XmlSkip(xml);
                continue;
            }
            if (*xml == '<' && xml[1] == '/')
                break;
            if (*xml)
                ++xml;
            int j = 0, i = 0;
            while (xml[i] && path[j]) {
                if (path[j] == '%' && path[j + 1] == '*') {
                    j += 2;
                    while (xml[i] && xml[i] != path[j])
                        ++i;
                } else if (xml[i] != path[j])
                    break;
                ++i;
                ++j;
            }
            unsigned char ch = xml[i];
            if (!ch)
                break;
            if (ch <= ' ' || ch == '>' || ch == '/') {
                if (!path[j]) {
                    result = xml - 1;
                    if (!path[j])
                        break;
                } else if (path[j] == '.' && ch != '/') {
                    while (*xml && *xml != '>')
                        ++xml;
                    if (!path[j + 1]) {
                        result = *xml ? xml + 1 : 0;
                    } else if (*xml)
                        result = XmlFind(xml + 1, path + j + 1);
                    break;
                }
            }
            xml = XmlSkip(xml - 1);
        } while (xml);
    return result;
}
}

// From src/ThirdParty_DirtySDK/0x0044FEC0_DirtySDK_XmlNext.cpp
namespace DirtySDK
{
unsigned char* XmlSkip(unsigned char*);
// FUNCTION: 0x0044FEC0
unsigned char* XmlNext(unsigned char* p)
{
    while (*p && *p != '<')
        ++p;
    unsigned char* q = XmlSkip(p);
    while (q) {
        while (*q && *q != '<')
            ++q;
        int i = 0;
        while (q[i] > ' ' && q[i] != '>' && p[i] > ' ' && p[i] != '>' && q[i] == p[i])
            ++i;
        if ((q[i] <= ' ' || q[i] == '>') && (p[i] <= ' ' || p[i] == '>'))
            break;
        q = XmlSkip(q);
    }
    return q;
}
}

// From src/ThirdParty_DirtySDK/0x004500A0_DirtySDK_XmlContentGetInteger.cpp
namespace DirtySDK
{
__forceinline unsigned char* Content(unsigned char* p)
{
    if (p && *p == '<') {
        unsigned char c = *p;
        do {
            if (c == '>') {
                if (*p) {
                    if (p[-1] == '/')
                        p = 0;
                    else
                        ++p;
                }
                break;
            }
            c = *++p;
        } while (c);
    } else
        p = 0;
    return p;
}
// FUNCTION: 0x004500A0
int XmlContentGetInteger(unsigned char* p, int fallback)
{
    int sign = 1;
    p = Content(p);
    if (!p)
        return fallback;
    while (*p && *p <= ' ')
        ++p;
    if (*p == '+')
        ++p;
    if (*p == '-') {
        sign = -1;
        ++p;
    }
    int value = 0;
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p & 15);
        ++p;
    }
    return value * sign;
}
}

// From src/ThirdParty_DirtySDK/0x00450130_DirtySDK_XmlContentGetAddress.cpp
namespace DirtySDK
{
__forceinline unsigned char* content(unsigned char* text)
{
    if (text && *text == '<') {
        unsigned char ch = '<';
        do {
            if (ch == '>') {
                if (*text) {
                    if (text[-1] == '/')
                        text = 0;
                    else
                        ++text;
                }
                break;
            }
            ch = *++text;
        } while (ch);
    } else
        text = 0;
    return text;
}
// FUNCTION: 0x00450130
unsigned int XmlContentGetAddress(unsigned char* text, unsigned int fallback)
{
    text = content(text);
    if (!text)
        return fallback;
    unsigned int count = 0, result = 0;
    do {
        unsigned int octet = 0;
        unsigned char ch = *text;
        while (ch >= '0' && ch <= '9') {
            octet = (ch & 15) + octet * 10;
            ch = *++text;
        }
        if (count < 3 && *text != '.')
            return fallback;
        result = (result << 8) | octet;
        ++count;
        ++text;
    } while (count < 4);
    return result;
}
}

// From src/ThirdParty_DirtySDK/0x0044FAE0_DirtySDK_XmlIsCDataStart.cpp
namespace DirtySDK
{

// FUNCTION: 0x0044FAE0
static int XmlIsCDataStart(const char* pXml, const char** ppOut)
{
    static const char strCDataStart[] = "<![CDATA[";
    int i;
    for (i = 0; i < 9; ++i) {
        if (pXml[i] != strCDataStart[i]) {
            return 0;
        }
    }
    if (ppOut != 0) {
        *ppOut = pXml + 9;
    }
    return 1;
}

int XmlIsCDataStart_Caller(const char* pXml, const char** ppOut)
{
    return XmlIsCDataStart(pXml, ppOut);
}

}

// From src/ThirdParty_DirtySDK/0x0044FB20_DirtySDK_XmlIsCDataEnd.cpp
namespace DirtySDK
{

// FUNCTION: 0x0044FB20
static int XmlIsCDataEnd(const char* pXml, const char** ppOut)
{
    static const char strCDataEnd[] = "]]>";
    int i;
    for (i = 0; i < 3; ++i) {
        if (pXml[i] != strCDataEnd[i]) {
            return 0;
        }
    }
    if (ppOut != 0) {
        *ppOut = pXml + 3;
    }
    return 1;
}

int XmlIsCDataEnd_Caller(const char* pXml, const char** ppOut)
{
    return XmlIsCDataEnd(pXml, ppOut);
}

}

// From src/ThirdParty_DirtySDK/0x0044F860_DirtySDK_XmlDecodeEntity.cpp
namespace DirtySDK {

static const unsigned char _Xml_Hex[256] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,1,2,3,4,5,6,7,8,9,0,0,0,0,0,0,
    0,10,11,12,13,14,15,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,10,11,12,13,14,15,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

// FUNCTION: 0x0044F860
static const unsigned char* XmlDecodeEntity(const unsigned char* pXml, unsigned char* pOut) {
    *pOut = '~';
    if (pXml[0] == '#') {
        unsigned int val;
        if (pXml[1] == 'x') {
            pXml += 2;
            for (val = 0; *pXml != 0 && _Xml_Hex[*pXml] > 0; ++pXml) {
                val = (val << 4) | _Xml_Hex[*pXml];
            }
            *pOut = (unsigned char)val;
        } else {
            pXml += 1;
            for (val = 0; *pXml >= '0' && *pXml <= '9'; ++pXml) {
                val = (val * 10) + (*pXml & 15);
            }
            *pOut = (unsigned char)val;
        }
    } else if (pXml[0] == 'a' && pXml[1] == 'm' && pXml[2] == 'p') {
        pXml += 3;
        *pOut = '&';
    } else if (pXml[0] == 'a' && pXml[1] == 'p' && pXml[2] == 'o' && pXml[3] == 's') {
        pXml += 4;
        *pOut = '\'';
    } else if (pXml[0] == 'q' && pXml[1] == 'u' && pXml[2] == 'o' && pXml[3] == 't') {
        pXml += 4;
        *pOut = '"';
    } else if (pXml[0] == 'l' && pXml[1] == 't') {
        pXml += 2;
        *pOut = '<';
    } else if (pXml[0] == 'g' && pXml[1] == 't') {
        pXml += 2;
        *pOut = '>';
    }
    if (*pXml == ';') {
        pXml += 1;
    }
    return pXml;
}

int XmlDecodeEntity_Caller(const unsigned char* pXml, unsigned char* pOut, int iLen) {
    int i;
    for (i = 1; i < iLen; ++i) {
        if (*pXml == '\0') break;
        if (*pXml == '&') {
            pXml = XmlDecodeEntity(pXml + 1, pOut++);
        } else {
            *pOut++ = *pXml++;
        }
    }
    *pOut = 0;
    return i - 1;
}

}

// From src/ThirdParty_DirtySDK/0x0044FB60_DirtySDK_XmlSkip.cpp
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

// From src/ThirdParty_DirtySDK/0x004502A0_DirtySDK_XmlAttribGetInteger.cpp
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
