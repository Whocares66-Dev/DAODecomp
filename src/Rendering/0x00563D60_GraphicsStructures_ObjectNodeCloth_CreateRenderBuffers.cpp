namespace D3DDriver {

class D3DDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void* vf54(unsigned usage, unsigned length, unsigned pool, unsigned fvf, unsigned p5, unsigned p6);
    virtual void* vf58(unsigned usage, unsigned length, unsigned pool, unsigned fmt);
};

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual D3DDevice* GetDevice();
};

}

namespace GraphicsStructures {

struct MeshBuffers {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
};

class ObjectNodeCloth {
public:
    bool CreateRenderBuffers(MeshBuffers* meshData);
    void ReleaseRenderBuffers();
private:
    char pad0[0x440];
    unsigned int vertexStride;
    char pad1[0x488 - 0x444];
    void* vertexBuffer;
    void* indexBuffer;
};

}

// FUNCTION: 0x00563D60
bool GraphicsStructures::ObjectNodeCloth::CreateRenderBuffers(MeshBuffers* meshData)
{
    ReleaseRenderBuffers();
    if (meshData->f00 != 0 && meshData->f04 != 0 && meshData->f18 != 0 && vertexStride != 0) {
        vertexBuffer = 0;
        indexBuffer = 0;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        D3DDriver::D3DDevice* dev = mgr->GetDevice();
        vertexBuffer = dev->vf54(0, meshData->f10 * vertexStride, 3, 1, 0, 0);
        indexBuffer = dev->vf58(0, meshData->f20 * 4, 3, 1);
        if (indexBuffer != 0 && vertexBuffer != 0) {
            return true;
        }
        ReleaseRenderBuffers();
    }
    return false;
}
