#include "DirtySDK/Xml.h"

namespace DirtySDK {

static __declspec(noinline) const unsigned char* XmlDecodeEntity(const unsigned char* src, unsigned char* dst) {
    if (*src == '#') {
        unsigned int val = 0;
        ++src;
        while (*src >= '0' && *src <= '9') {
            val = val * 10 + (*src++ - '0');
        }
        *dst = (unsigned char)val;
    } else if (src[0] == 'l' && src[1] == 't' && src[2] == ';') {
        *dst = '<';
        src += 3;
    } else if (src[0] == 'g' && src[1] == 't' && src[2] == ';') {
        *dst = '>';
        src += 3;
    } else {
        *dst = '&';
        return src;
    }
    if (*src == ';') {
        ++src;
    }
    return src;
}

static __declspec(noinline) const unsigned char* XmlAttribValue(const unsigned char* xml, const unsigned char* name) {
    if (!name || !xml) {
        return 0;
    }
    if (*name == '=') {
        return name;
    }
    const unsigned char* p = xml;
    while (*p && *p != '>') {
        if (*p == *name) {
            return p + 1;
        }
        ++p;
    }
    return 0;
}

// FUNCTION: 0x004501C0
int XmlAttribGetString(const char* xml, const char* name, unsigned char* dest, int size, const unsigned char* fallback) {
    if (!dest || size < 1) {
        return -1;
    }
    const unsigned char* value = XmlAttribValue((const unsigned char*)xml, (const unsigned char*)name);
    int i;
    if (value != 0) {
        while (*value && *value <= ' ') {
            ++value;
        }
        unsigned char quote;
        if (*value == '"' || *value == '\'') {
            quote = *value++;
        } else {
            quote = 0;
        }
        for (i = 1; i < size; ++i) {
            unsigned char ch = *value;
            if (ch == quote || !ch || ch == '>') {
                break;
            }
            if (ch == '&') {
                value = XmlDecodeEntity(value + 1, dest);
                ++dest;
            } else {
                *dest++ = ch;
                ++value;
            }
        }
        *dest = 0;
    } else if (fallback != 0) {
        for (i = 1; i < size && *fallback != 0; ++i) {
            *dest++ = *fallback++;
        }
        *dest = 0;
    } else {
        i = 0;
    }
    return i - 1;
}

int XmlAttribGetInteger(const char* xml, const char* name, int fallback) {
    const unsigned char* p = XmlAttribValue((const unsigned char*)xml, (const unsigned char*)name);
    if (!p) return fallback;
    return *p;
}

}
