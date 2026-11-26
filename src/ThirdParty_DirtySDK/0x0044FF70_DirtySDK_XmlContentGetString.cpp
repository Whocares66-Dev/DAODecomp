#include "DirtySDK/Xml.h"

namespace DirtySDK {

extern const unsigned char DAT_00ae6f70[256];

static const char* XmlDecodeEntity(const char* pSrc, unsigned char* pDst) {
    *pDst = '~';
    if (*pSrc == '#') {
        unsigned int val = 0;
        if (pSrc[1] == 'x') {
            pSrc += 2;
            while (*pSrc != '\0' && DAT_00ae6f70[(unsigned char)*pSrc] > 0) {
                val = (val << 4) | DAT_00ae6f70[(unsigned char)*pSrc];
                ++pSrc;
            }
            *pDst = (unsigned char)val;
        } else {
            ++pSrc;
            while ((unsigned char)*pSrc >= '0' && (unsigned char)*pSrc <= '9') {
                val = (val * 10) + (*pSrc & 0xf);
                ++pSrc;
            }
            *pDst = (unsigned char)val;
        }
    } else if (pSrc[0] == 'a' && pSrc[1] == 'm' && pSrc[2] == 'p') {
        *pDst = '&';
        pSrc += 3;
    } else if (pSrc[0] == 'a' && pSrc[1] == 'p' && pSrc[2] == 'o' && pSrc[3] == 's') {
        *pDst = '\'';
        pSrc += 4;
    } else if (pSrc[0] == 'q' && pSrc[1] == 'u' && pSrc[2] == 'o' && pSrc[3] == 't') {
        *pDst = '"';
        pSrc += 4;
    } else if (pSrc[0] == 'l' && pSrc[1] == 't') {
        *pDst = '<';
        pSrc += 2;
    } else if (pSrc[0] == 'g' && pSrc[1] == 't') {
        *pDst = '>';
        pSrc += 2;
    }
    if (*pSrc == ';') {
        ++pSrc;
    }
    return pSrc;
}

static const char* XmlContent(const char* pXml) {
    if (pXml != 0 && *pXml == '<') {
        while (*pXml != '\0' && *pXml != '>') {
            ++pXml;
        }
        if (*pXml == '>') {
            if (pXml[-1] == '/') {
                return 0;
            }
            return pXml + 1;
        }
        return pXml;
    }
    return 0;
}

static int XmlIsCDataStart(const char* pXml, const char** ppOut) {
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

static __forceinline int XmlIsCDataEnd(const char* pXml, const char** ppOut) {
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

// FUNCTION: 0x0044FF70
int XmlContentGetString(const char* xml, unsigned char* dest, int size, const unsigned char* fallback) {
    int count;
    if (dest == 0 || size < 1) {
        return -1;
    }
    const char* p = XmlContent(xml);
    if (p != 0) {
        while (*p != 0 && (unsigned char)*p <= ' ') {
            ++p;
        }
        int isCData = XmlIsCDataStart(p, &p);
        for (count = 1; count < size; ++count) {
            if (*p == 0) {
                break;
            }
            if (isCData) {
                if (XmlIsCDataEnd(p, 0)) {
                    break;
                }
                *dest++ = (unsigned char)*p++;
            } else {
                if (*p == '<') {
                    break;
                }
                if (*p == '&') {
                    p = XmlDecodeEntity(p + 1, dest);
                    ++dest;
                } else {
                    *dest++ = (unsigned char)*p++;
                }
            }
        }
        while (count > 1 && dest[-1] <= ' ') {
            --count;
            --dest;
        }
        *dest = 0;
    } else if (fallback != 0) {
        for (count = 1; count < size && *fallback != 0; ++count) {
            *dest++ = *fallback++;
        }
        *dest = 0;
    } else {
        count = 0;
    }
    return count - 1;
}

const char* XmlHelpers_Caller(const char* p, unsigned char* d, const char** o) {
    const char* c = XmlContent(p);
    if (c && XmlIsCDataStart(c, o)) {
        return XmlDecodeEntity(c, d);
    }
    return c;
}

}
