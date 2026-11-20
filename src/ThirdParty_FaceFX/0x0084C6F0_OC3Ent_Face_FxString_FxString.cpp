namespace OC3Ent {
namespace Face {
void FxFree(void*, int);
class FxString {
public:
    void* data;
    int size;
    ~FxString();
};
}
}

// FUNCTION: 0x0084C6F0
OC3Ent::Face::FxString::~FxString() {
    if (data) {
        OC3Ent::Face::FxFree(data, size);
        data = 0;
        size = 0;
    }
}
