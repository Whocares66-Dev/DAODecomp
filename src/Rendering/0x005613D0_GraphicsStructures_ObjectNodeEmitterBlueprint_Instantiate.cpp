namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    int pad0[0x130 / 4];
    unsigned char flags130;

    void* CreateNode(char** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    void* CreatePhysicsEmitter(char** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    void* CreateStandardEmitter(char** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
};

}

// FUNCTION: 0x005613D0
void* GraphicsStructures::ObjectNodeEmitterBlueprint::CreateNode(char** cursor, void* a2, void* owner, void* a4, void* a5, void* a6)
{
    if ((this->flags130 & 1) != 0) {
        return CreatePhysicsEmitter(cursor, a2, owner, a4, a5, a6);
    }
    return CreateStandardEmitter(cursor, a2, owner, a4, a5, a6);
}
