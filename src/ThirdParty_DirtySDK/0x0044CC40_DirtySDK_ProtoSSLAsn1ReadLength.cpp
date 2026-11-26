#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

// FUNCTION: 0x0044CC40
static const unsigned char* ProtoSSLAsn1ReadLength(const unsigned char* data, const unsigned char* end, unsigned int* tag, unsigned int* length) {
    if (length != 0) {
        *length = 0;
    }
    if (tag != 0) {
        *tag = 0;
    }
    if (data == 0) {
        return 0;
    }
    if (data == end) {
        return 0;
    }
    if (tag != 0) {
        *tag = *data;
    }
    ++data;
    if (data == end) {
        return 0;
    }
    unsigned int val = *data++;
    if (val > 0x7f) {
        int count = val & 0x7f;
        val = 0;
        while (count > 0) {
            if (data == end) {
                return 0;
            }
            val = (val << 8) | *data++;
            --count;
        }
    }
    if (length != 0) {
        *length = val;
    }
    return data;
}

int ProtoSSLParseCertificate(void* ssl, void* cert, unsigned char* der, int length) {
    unsigned int tag = 0;
    unsigned int len = 0;
    const unsigned char* p = ProtoSSLAsn1ReadLength(der, der + length, &tag, &len);
    return p != 0 ? (int)len : -1;
}

}
