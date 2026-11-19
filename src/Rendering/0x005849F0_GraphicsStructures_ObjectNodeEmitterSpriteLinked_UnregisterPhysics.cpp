namespace GraphicsStructures {

class PhysicsWorld {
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
    virtual void UnregisterBody(char* body);
};

class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char flags130;
};

class ObjectNodeEmitterSpriteLinked {
public:
    void UnregisterPhysics(PhysicsWorld* physicsWorld);
    unsigned int NextRingIndex(unsigned int index);
private:
    char pad0[0x154];
    char* unk154;
    char pad1[0x310 - 0x158];
    PhysicsFlags* unk310;
    char pad2[0x520 - 0x314];
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x005849F0
void GraphicsStructures::ObjectNodeEmitterSpriteLinked::UnregisterPhysics(PhysicsWorld* physicsWorld)
{
    if (unk310->flags130 & 1) {
        physicsWorld->UnregisterBody(unk154 + 0x160);
        unsigned int index = unk520;
        unsigned int end = unk524;
        while (index != end) {
            index = NextRingIndex(index);
        }
    }
}
