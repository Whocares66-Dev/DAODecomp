#include "DirtySDK/Xml.h"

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
