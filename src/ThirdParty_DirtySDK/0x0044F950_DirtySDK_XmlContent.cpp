#include "DirtySDK/Xml.h"

namespace DirtySDK {

// FUNCTION: 0x0044F950
static const char* XmlContent(const char* p) {
    if (p != 0 && *p == '<') {
        while (*p != '\0' && *p != '>') {
            ++p;
        }
        if (*p != '\0') {
            if (p[-1] == '/') {
                return 0;
            }
            ++p;
        }
        return p;
    }
    return 0;
}

const char* XmlContent_Caller(const char* p) {
    return XmlContent(p);
}

}
