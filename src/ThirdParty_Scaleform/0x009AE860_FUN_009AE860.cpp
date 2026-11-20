struct Target;
struct Ops { void* unk0; void (__fastcall *unk4)(Target*, int); };
struct Target { int unk0[2]; Ops* unk8; };
struct Slot { int unk0; Target* unk4; };
typedef struct {
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void vf14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48();
    int unk4[4]; Slot* unk14;
    void FUN_009AE860();
} Object;
// Calls the virtual method and clears the referenced slot.
// FUNCTION: 0x009AE860
void Object::FUN_009AE860() {
    unk48();
    Target** slot = &unk14->unk4;
    if (*slot) (*slot)->unk8->unk4(*slot, 0);
    *slot = 0;
}

