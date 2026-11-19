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
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};

template <>
class Array<SpriteParticle> {
public:
    Array(unsigned int n);
    ~Array();
    void* operator[](unsigned int index);
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x005527B0
GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::Array(unsigned int n)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (n != 0) {
        SetCapacity(n);
    }
}
