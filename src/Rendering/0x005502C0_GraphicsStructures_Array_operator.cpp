// Candidate for 0x005502C0 GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::operator[]

namespace GraphicsStructures {
struct PhysicsSpriteParticle {
    char pad[0x90];
};

template <class T>
class Array {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};

template <>
class Array<PhysicsSpriteParticle> {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x005502C0
void* GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::operator[](unsigned int index)
{
    return (void*)(index * 0x90 + unk0);
}
