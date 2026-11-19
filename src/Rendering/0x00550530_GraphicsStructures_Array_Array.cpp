namespace GraphicsStructures {
class __declspec(align(16)) PhysicsSpriteParticle {
public:
    ~PhysicsSpriteParticle();
private:
    int pad[0x24];
};

template<class T>
class Array {
public:
    ~Array();
private:
    T* data;
    int unk4, unk8;
};
}

// FUNCTION: 0x00550530
template<>
GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::~Array()
{
    delete[] data;
}
