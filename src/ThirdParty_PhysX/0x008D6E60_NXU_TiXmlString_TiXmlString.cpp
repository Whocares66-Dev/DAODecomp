#include <string.h>
#pragma intrinsic(strlen)
extern int DAT_00c3ec58;
namespace NXU {
class TiXmlString {
public:
    TiXmlString(const char* str);
    char* rep;
};
}
// FUNCTION: 0x008D6E60
NXU::TiXmlString::TiXmlString(const char* str) {
    unsigned len = strlen(str);
    if (len) {
        rep = (char*)new unsigned[(len + 15) / 4];
        *(unsigned*)rep = len;
        rep[len + 8] = 0;
        *((unsigned*)rep + 1) = len;
    } else {
        rep = (char*)&DAT_00c3ec58;
    }
    memcpy(rep + 8, str, *(unsigned*)rep);
}
