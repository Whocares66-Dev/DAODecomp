#include "../../include/OC3Ent/Face/FxString.h"

// From src/ThirdParty_FaceFX/0x0084C8D0_OC3Ent_Face_FxString_FxString.cpp
// FUNCTION: 0x0084C8D0
OC3Ent::Face::FxString::FxString(unsigned reserve)
    : buf(reserve == 0 ? 0 : reserve + 1) {}

// From src/ThirdParty_FaceFX/0x0084C930_OC3Ent_Face_FxString_FxString.cpp
// FUNCTION: 0x0084C930
OC3Ent::Face::FxString::FxString(const char* __restrict str, unsigned int len) {
    if (str) {
        if (len == 0xFFFFFFFF)
        {
            len = strlen(str);
        }
        if (len) {
            FxArrayBase<char> temp(len + 1);
            memcpy(temp.data, str, len);
            temp.length = len;
            buf.Swap(temp);
            buf.data[buf.length] = 0;
        }
    }
}

// From src/ThirdParty_FaceFX/0x0084CA40_OC3Ent_Face_FxString_Substring.cpp
// FUNCTION: 0x0084CA40
OC3Ent::Face::FxString* OC3Ent::Face::FxString::Substring(
    OC3Ent::Face::FxString* out, unsigned int pos, unsigned int count) {
    volatile int tmp = 0;
    if (pos < buf.length) {
        if (count == 0xFFFFFFFF)
            count = buf.length - pos;
        out->OC3Ent::Face::FxString::FxString(buf.data + pos, count);
    } else {
        out->OC3Ent::Face::FxString::FxString(0);
    }
    return out;
}

// From src/ThirdParty_FaceFX/0x0084CA90_OC3Ent_Face_FxString_ToWide.cpp
// FUNCTION: 0x0084CA90
OC3Ent::Face::FxWString* OC3Ent::Face::FxString::ToWide(OC3Ent::Face::FxWString* out) {
    volatile int tmp = 0;
    if (buf.data == 0) {
        void* p = OC3Ent::Face::FxAlloc(0x10);
        void* old = buf.data;
        buf.data = (char*)p;
        int oldSize = buf.size;
        buf.size = 0x10;
        *(volatile int*)&buf.length = 0;
        OC3Ent::Face::FxFree(old, oldSize);
    }
    ((char*)buf.data)[buf.length] = 0;
    ((OC3Ent::Face::FxWString*)out)->FxWString::FxWString((const char*)buf.data);
    return out;
}

