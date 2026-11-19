namespace GraphicsStructures {

class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char flags130;
};

class ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSprite();
    void UnregisterPhysics(void* physicsWorld);
private:
    char pad0[0x30c];
    PhysicsFlags* unk310;
};

}

// FUNCTION: 0x00550310
void GraphicsStructures::ObjectNodeEmitterSprite::UnregisterPhysics(void* physicsWorld)
{
    if (unk310->flags130 & 1) {
        void** pw = *(void***)physicsWorld;
        ((void (__thiscall*)(void*, void*))pw[19])(physicsWorld, (char*)this + 0x314);
        unsigned int count = 0;
        unsigned int n = ((unsigned int (__thiscall*)(void*))(*(void***)this)[39])(this);
        if (n > 0) {
            do {
                ++count;
                n = ((unsigned int (__thiscall*)(void*))(*(void***)this)[39])(this);
            } while (count < n);
        }
    }
}
