#include "DirtySDK/Xml.h"

namespace DirtySDK {

// FUNCTION: 0x0044FAE0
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

int XmlIsCDataStart_Caller(const char* pXml, const char** ppOut) {
    return XmlIsCDataStart(pXml, ppOut);
}

}
