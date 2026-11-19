namespace Physics {
class MeshShapeData;
class MeshShapePrototype {
public:
    char pad0[0xfc];
    MeshShapeData* unkFC;
    void SetMesh(void* mesh);
};
}

namespace Physics {
class MeshShapeData {
public:
    virtual void ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x0081B280
void Physics::MeshShapePrototype::SetMesh(void* mesh)
{
    if (unkFC != 0) {
        unkFC->ScalarDelete(1);
        unkFC = (MeshShapeData*)mesh;
        return;
    }
    unkFC = (MeshShapeData*)mesh;
}
