namespace OC3Ent { namespace Face {
class FxMemoryAllocationPolicy {
public:
    FxMemoryAllocationPolicy(int a, unsigned char b, int c, int d, int e);
};
} }

// FUNCTION: 0x00A08470
OC3Ent::Face::FxMemoryAllocationPolicy::FxMemoryAllocationPolicy(int a, unsigned char b, int c, int d, int e) {
    *(int*)this = a;
    *((unsigned char*)this + 4) = b;
    *(int*)((char*)this + 8) = c;
    *(int*)((char*)this + 12) = d;
    *(int*)((char*)this + 16) = e;
}
