void operator_delete(void* p);

namespace GraphicsStructures {
class __declspec(align(16)) PhysicsSpriteParticle {
public:
    PhysicsSpriteParticle();
    ~PhysicsSpriteParticle();
    void* CopyActorFrom(void* other);
    int pad[0x90 / 4];
};

template<class T>
class Array {
public:
    void SetCapacity(unsigned int n);
    T* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x00550560
void GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::SetCapacity(unsigned int n)
{
    PhysicsSpriteParticle* old = data;
    capacity = n;
    data = new PhysicsSpriteParticle[n];
    for (unsigned int i = 0; i < size; ++i) {
        data[i].CopyActorFrom(&old[i]);
    }
    if (old != 0) {
        delete[] old;
    }
}
