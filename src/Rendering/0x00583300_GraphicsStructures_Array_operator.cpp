// Candidate for 0x00583300 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[]

namespace GraphicsStructures {
struct MeshParticle {
    char pad[0x60];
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
class Array<MeshParticle> {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x00583300
void* GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[](unsigned int index)
{
    return (void*)(index * 0x60 + unk0);
}
