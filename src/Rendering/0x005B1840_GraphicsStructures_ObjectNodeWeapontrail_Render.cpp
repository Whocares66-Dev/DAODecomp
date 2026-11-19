namespace GraphicsStructures {

class IDrawable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Draw(void* a, void* b, unsigned c);
};

class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class IRenderableNodeStandIn {
public:
    int pad0[16];
    char unk40;
    char unk41;
    char unk42;
    void Render(void* ctx);
};

class ObjectNodeWeapontrail : public ObjectNodeWeaponBase, public IRenderableNodeStandIn {
public:
    void UpdateTrail();
};

// FUNCTION: 0x005B1840
void IRenderableNodeStandIn::Render(void* ctx)
{
    if (unk40 != 0 || unk42 != 0) {
        char* base = (char*)this;
        static_cast<ObjectNodeWeapontrail*>(this)->UpdateTrail();
        ((IDrawable*)*(void**)(base - 0x30))->Draw(*(void**)(base - 0x14), ctx, 1);
    }
}

}
