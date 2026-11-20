namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, int);
class FxArray {
public:
    void* data;
    unsigned size;
    unsigned capacity;
    ~FxArray();
};
}}

// FUNCTION: 0x00A157E0
OC3Ent::Face::FxArray::~FxArray() {
    OC3Ent::Face::FxFree(data, size);
    data = 0;
    capacity = 0;
    size = 0;
}
