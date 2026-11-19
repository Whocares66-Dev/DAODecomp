// Candidate for 0x0055A3B0 GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer.

namespace D3DDriver {
class D3DGraphicsDevice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void UnlockBuffer(void* buffer);
};

class D3DGraphicsDriverManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual D3DGraphicsDevice* unk7();
    static D3DGraphicsDriverManager* Get();
};
}

class Stub {
public:
    void* GetDword_0x0();
};

class ObjectBlueprint {
public:
    void* GetMesh();
};

class Owner58 {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void* GetBlueprintMesh(int index);
};

class Obj38 {
public:
    int pad0[0x154 / 4];
    int index154;
};

class MeshObj {
public:
    int pad0[0x2c / 4];
    void* field2c;
};

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    void UnlockVertexBuffer();
};
}

// FUNCTION: 0x0055A3B0
void GraphicsStructures::ObjectNodeMesh::UnlockVertexBuffer()
{
    char* self = reinterpret_cast<char*>(this);
    int index = (*reinterpret_cast<Obj38**>(self - 0x38))->index154;
    Owner58* owner = *reinterpret_cast<Owner58**>(self - 0x58);
    void* bp = owner->GetBlueprintMesh(index);
    void* mesh = reinterpret_cast<Stub*>(bp)->GetDword_0x0();
    void* m = reinterpret_cast<ObjectBlueprint*>(mesh)->GetMesh();
    void* d = reinterpret_cast<Stub*>(m)->GetDword_0x0();
    void* buf = reinterpret_cast<MeshObj*>(d)->field2c;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DGraphicsDevice* dev = mgr->unk7();
    dev->UnlockBuffer(buf);
}
