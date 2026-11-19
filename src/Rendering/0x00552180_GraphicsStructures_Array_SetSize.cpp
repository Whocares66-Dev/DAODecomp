// Candidate for 0x00552180 GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::SetSize.

namespace GraphicsStructures {
__declspec(align(16)) class PhysicsSpriteParticle {
public:
    ~PhysicsSpriteParticle();
    int pad0[0x24];
};

class Array {
public:
    PhysicsSpriteParticle* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
    void SetSize(unsigned int n);
};
}

// FUNCTION: 0x00552180
void GraphicsStructures::Array::SetSize(unsigned int n)
{
    if (n == 0) {
        if (data != 0) {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity) {
        SetCapacity(n);
    }
    size = n;
}
