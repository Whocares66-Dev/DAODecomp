#include "DirtySDK/Xml.h"

namespace DirtySDK {

// FUNCTION: 0x0044FB20
static int XmlIsCDataEnd(const char* pXml, const char** ppOut) {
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

int XmlIsCDataEnd_Caller(const char* pXml, const char** ppOut) {
    return XmlIsCDataEnd(pXml, ppOut);
}

}
