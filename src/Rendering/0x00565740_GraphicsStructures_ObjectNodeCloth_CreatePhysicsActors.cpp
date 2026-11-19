namespace GraphicsStructures {

class ObjectNode {
public:
    void CreatePhysicsActors(void* physicsScene);
    int pad0[0x174 / 4];
    void* blueprint;
};

class ObjectNodeCloth : public ObjectNode {
public:
    void CreatePhysicsActors(void* physicsObject);
private:
    void* CreateMeshData();
    bool CreateRenderBuffers(void* meshData);
    bool CreateDrawBatch(void* meshData);
    void ReleaseMeshData(void* meshData);
    int pad1[(0x3d4 - 0x178) / 4];
    void* physicsCloth;
};

}

// FUNCTION: 0x00565740
void GraphicsStructures::ObjectNodeCloth::CreatePhysicsActors(void* physicsObject)
{
    ObjectNode::CreatePhysicsActors(physicsObject);
    void* meshData = CreateMeshData();
    if (meshData != 0) {
        if (!CreateRenderBuffers(meshData)) {
            ReleaseMeshData(meshData);
            return;
        }
        if (!CreateDrawBatch(meshData)) {
            ReleaseMeshData(meshData);
            return;
        }
        void** physVt;
        void* bp = blueprint;
        void* sim = ((void*(__thiscall*)(void*))(*(void***)bp)[34])(bp);
        physVt = *(void***)physicsObject;
        void* r = ((void*(__thiscall*)(void*, void*, void*, void*))physVt[7])(physicsObject, *(void**)((char*)sim + 0x188), ((void*(__thiscall*)(void*))(*(void***)this)[10])(this), meshData);
        physicsCloth = r;
    }
}
