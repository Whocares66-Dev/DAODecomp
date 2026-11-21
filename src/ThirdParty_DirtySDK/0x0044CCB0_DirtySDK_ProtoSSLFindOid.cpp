#include <string.h>
namespace DirtySDK {
struct OidEntry { int id; int length; unsigned char oid[16]; };
extern OidEntry g_asn1OidTable[];
// FUNCTION: 0x0044CCB0
int ProtoSSLFindOid(const unsigned char* oid, int length) {
    int i = 0;
    int result = 0;
    do {
        if (length >= g_asn1OidTable[i].length && memcmp(oid, g_asn1OidTable[i].oid, g_asn1OidTable[i].length) == 0)
            { result = g_asn1OidTable[i].id; break; }
        ++i;
    } while (g_asn1OidTable[i].id != 0);
    return result;
}
}


