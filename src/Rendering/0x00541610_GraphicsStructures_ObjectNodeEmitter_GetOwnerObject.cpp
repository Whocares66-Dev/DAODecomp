namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    void* GetOwnerObject();
};

}

// FUNCTION: 0x00541610
void* GraphicsStructures::ObjectNodeEmitter::GetOwnerObject()
{
    int v = *(int*)((char*)this - 0x2c);
    if (v != 0) {
        return (void*)(v + 8);
    }
    return (void*)0;
}
