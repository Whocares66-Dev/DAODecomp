#include "DirtySDK/Xml.h"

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
