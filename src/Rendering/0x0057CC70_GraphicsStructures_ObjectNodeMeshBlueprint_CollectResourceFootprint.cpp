namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    int pad0[0x124 / 4];
    void CollectResourceFootprint(void* collector);
};

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void Unk2(void* collector);
    virtual void vslot3();
    virtual void vslot4();
    virtual void Unk5(void* collector);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    int pad1[(0x174 - 0x124) / 4];
    Stub unk174;
    int gap178;
    Stub unk17C;
    int gap180;
    Stub unk184;
    int gap188;
    Stub unk18C;
    int gap190;
    Stub unk194;
    int gap198;
    Obj* unk19C;
    Obj* unk1A0;
    void CollectResourceFootprint(void* collector);
};

}

// FUNCTION: 0x0057CC70
void GraphicsStructures::ObjectNodeMeshBlueprint::CollectResourceFootprint(void* collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    if (unk174.unk0 != 0) {
        unk174.GetDword_0x0()->Unk2(collector);
    }
    if (unk17C.unk0 != 0) {
        unk17C.GetDword_0x0()->Unk2(collector);
    }
    if (unk184.unk0 != 0) {
        unk184.GetDword_0x0()->Unk2(collector);
    }
    if (unk18C.unk0 != 0) {
        unk18C.GetDword_0x0()->Unk2(collector);
    }
    if (unk194.unk0 != 0) {
        unk194.GetDword_0x0()->Unk2(collector);
    }
    if (unk19C != 0) {
        unk19C->Unk5(collector);
    }
    if (unk1A0 != 0) {
        unk1A0->Unk5(collector);
    }
}
