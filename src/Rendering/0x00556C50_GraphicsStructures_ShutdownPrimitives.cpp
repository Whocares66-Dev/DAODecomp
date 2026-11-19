namespace General {
class SafePointer {
public:
    void* Assign(void* target);
private:
    int unk0;
    int unk4;
};
}

class SubmitDriver {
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
    virtual void vf54();
    virtual void vf58();
    virtual void Release(void* buffer);
};

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

extern General::SafePointer g_primitiveBoxMesh;
extern General::SafePointer g_primitiveConeMesh;
extern General::SafePointer g_primitiveCylinderMesh;
extern General::SafePointer g_primitiveCapsuleMesh;
extern General::SafePointer g_primitiveSphereMesh;
extern void* g_primitiveSphereVertexBuffer;
extern void* g_primitiveBoxVertexBuffer;
extern void* g_primitiveSphereIndexBuffer;
extern void* g_primitiveBoxIndexBuffer;
extern int DAT_00c31aa8;

class GraphicsStructures {
public:
    static void __cdecl ShutdownPrimitives(void);
};

// FUNCTION: 0x00556C50
void __cdecl GraphicsStructures::ShutdownPrimitives(void)
{
    g_primitiveBoxMesh.Assign(0);
    g_primitiveConeMesh.Assign(0);
    g_primitiveCylinderMesh.Assign(0);
    g_primitiveCylinderMesh.Assign(0);
    g_primitiveCapsuleMesh.Assign(0);
    g_primitiveSphereMesh.Assign(0);
    SubmitDriver* drv = (SubmitDriver*)Graphics::GetSubmitDriver();
    if (g_primitiveSphereVertexBuffer != 0) {
        drv->Release(g_primitiveSphereVertexBuffer);
        g_primitiveSphereVertexBuffer = 0;
    }
    if (g_primitiveBoxVertexBuffer != 0) {
        drv->Release(g_primitiveBoxVertexBuffer);
        g_primitiveBoxVertexBuffer = 0;
    }
    if (g_primitiveSphereIndexBuffer != 0) {
        drv->Release(g_primitiveSphereIndexBuffer);
        g_primitiveSphereIndexBuffer = 0;
    }
    if (g_primitiveBoxIndexBuffer != 0) {
        drv->Release(g_primitiveBoxIndexBuffer);
        g_primitiveBoxIndexBuffer = 0;
    }
    DAT_00c31aa8 = 0;
}
