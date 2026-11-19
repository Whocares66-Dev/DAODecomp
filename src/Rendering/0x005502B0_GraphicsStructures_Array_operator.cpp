// Candidate for 0x005502B0 GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::operator[]

namespace GraphicsStructures {
struct SpriteParticle {
    char pad[0x80];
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
class Array<SpriteParticle> {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x005502B0
void* GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::operator[](unsigned int index)
{
    return (void*)(index * 0x80 + unk0);
}
