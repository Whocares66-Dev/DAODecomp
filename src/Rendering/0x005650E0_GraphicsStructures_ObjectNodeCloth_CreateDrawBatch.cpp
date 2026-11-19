// Candidate for 0x005650E0 GraphicsStructures::ObjectNodeCloth::CreateDrawBatch.

namespace Math {
struct Vector4f {
    void* a;
    int b;
    int c;
    int d;
};
}

namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
private:
    int pad[4];
};
}

struct MeshBuffers {
    int pad0[2];
    int unk8;
    int pad1;
    int unk10;
};

namespace D3DDriver {

class D3DDevice {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual int CreateDrawBuffer(void* indexBuffer, void* batch, int a, int b, int c, int d, int e,
                                 void* vertexDecl, int f, int g, int h);
};

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual D3DDevice* GetDevice();
};

}

namespace GraphicsStructures {

class ObjectNode {
public:
    void ReleaseDrawBatch();
};

class ObjectNodeCloth {
public:
    bool CreateDrawBatch(MeshBuffers* meshData);
private:
    int pad0[0x16c / 4];
    int unk16c;
    int pad1[(0x3f0 - 0x170) / 4];
    void* vertexDeclaration;
    int pad2[(0x488 - 0x3f4) / 4];
    void* vertexBuffer;
    void* indexBuffer;
};

}

// FUNCTION: 0x005650E0
bool GraphicsStructures::ObjectNodeCloth::CreateDrawBatch(MeshBuffers* meshData)
{
    reinterpret_cast<ObjectNode*>(this)->ReleaseDrawBatch();
    if (meshData != 0 && vertexBuffer != 0 && indexBuffer != 0) {
        void* vb = vertexBuffer;
        Math::Vector4f elem;
        elem.a = vb;
        elem.b = 0;
        elem.c = 0;
        elem.d = meshData->unk8;
        std::vector<Math::Vector4f> batch(0);
        batch.push_back(elem);
        D3DDriver::D3DDevice* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
        unk16c = device->CreateDrawBuffer(indexBuffer, &batch, 0, 0, 0, 0, 0,
                                          vertexDeclaration, meshData->unk10, 0, 1);
        return true;
    }
    return false;
}
