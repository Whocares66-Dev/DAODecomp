namespace OC3Ent {
namespace Face {
class FxString {
public:
    char* data;
    unsigned int unk4;
    unsigned int size;
    FxString(unsigned int reserve);
    FxString(const char* str, unsigned int len);
    FxString* Substring(FxString* out, unsigned int pos, unsigned int count);
};
}
}

// FUNCTION: 0x0084CA40
OC3Ent::Face::FxString* OC3Ent::Face::FxString::Substring(
    OC3Ent::Face::FxString* out, unsigned int pos, unsigned int count) {
    volatile int tmp = 0;
    if (pos < size) {
        if (count == 0xFFFFFFFF)
            count = size - pos;
        out->OC3Ent::Face::FxString::FxString(data + pos, count);
    } else {
        out->OC3Ent::Face::FxString::FxString(0);
    }
    return out;
}






