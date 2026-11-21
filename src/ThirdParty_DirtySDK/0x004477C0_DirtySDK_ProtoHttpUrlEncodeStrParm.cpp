// The first 256 entries classify input bytes. The hex digits follow them.
extern const char DAT_00BF1EA8[];

namespace DirtySDK {

// FUNCTION: 0x004477C0
int ProtoHttpUrlEncodeStrParm(char* dst, int size, const char* prefix, const char* value) {
    --size;
    while (*dst && size > 0) {
        ++dst;
        --size;
    }
    while (*prefix && size > 0) {
        *dst++ = *prefix++;
        --size;
    }

    while (*value && size > 2) {
        char raw = *value++;
        if (DAT_00BF1EA8[(unsigned char)raw] == '0') {
            unsigned int ch = raw & 0xff;
            *dst++ = '%';
            *dst++ = DAT_00BF1EA8[256 + (ch >> 4)];
            *dst++ = DAT_00BF1EA8[256 + (ch & 0x0f)];
            size -= 3;
        } else {
            *dst++ = raw;
            --size;
        }
    }

    while (*value && size > 0 && DAT_00BF1EA8[(unsigned char)*value] != '0') {
        *dst++ = *value++;
        --size;
    }
    *dst = '\0';
    return 0;
}

} // namespace DirtySDK
