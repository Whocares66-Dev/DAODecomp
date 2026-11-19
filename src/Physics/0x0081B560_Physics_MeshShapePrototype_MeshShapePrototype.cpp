namespace Physics {
class MeshShapeData;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

class ShapePrototype {
public:
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void Clone();
    ShapePrototype(int kind, const Vec4& a, const Vec4& b);
    char pad0[0xe0 - 4];
};

class MeshShapePrototype : public ShapePrototype {
public:
    MeshShapePrototype();
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
    virtual void Clone();
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    MeshShapeData* unkFC;
    int unk100;
    float unk104;
    int unk108;
    unsigned char unk10C;
};
}

// FUNCTION: 0x0081B560
Physics::MeshShapePrototype::MeshShapePrototype()
    : ShapePrototype(5, Vec4(0.0f, 0.0f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f))
{
    unkE0 = 0;
    unk104 = 0.0f;
    unkE4 = 0;
    unkE8 = 0;
    unkEC = 0;
    unkF0 = 0;
    unkF4 = 0;
    unkF8 = 0;
    unkFC = 0;
    unk100 = 0;
    unk108 = 0;
    unk10C = 0;
}
