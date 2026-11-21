namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int stand_in[7];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

struct MeshChunk {
    int pad0[8];
    void* vertexData;   // +0x20
    int pad1[2];
    int unk2c;          // +0x2c
    int pad2;
    int unk34;          // +0x34
    int unk38;          // +0x38
    int unk3c;          // +0x3c
    int pad3[3];
    int unk4c;          // +0x4c
};

struct Range {
    int pad;
    char* first;        // +4
    char* last;         // +8
};

namespace GraphicsStructures {
unsigned int GetVertexStride(void* elements);
}
void __cdecl _invalid_parameter_noinfo();

namespace Physics {
class ClothMeshPrototype {
public:
    ClothMeshPrototype(float t) : unk04(0), count08(0), stride0c(0), unk10(0), unk14(0), unk18(0), flags1c(0), unk20(0), unk24(0), points28(0), indices2c(0), unk30(0), tolerance34(t) {}
    virtual ~ClothMeshPrototype() {}
    int unk04;
    int count08;
    int stride0c;
    int unk10;
    int unk14;
    int unk18;
    int flags1c;
    int unk20;
    int unk24;
    char* points28;
    char* indices2c;
    int unk30;
    float tolerance34;
};

class MemoryStream {
public:
    MemoryStream();
    virtual ~MemoryStream();
    int unk04;
};

class PhysicsManager {
public:
    static PhysicsManager* Get();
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
    virtual bool CookClothMesh(ClothMeshPrototype* proto, MemoryStream* stream);
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad[(0xb8 - 4) / 4];
    MeshChunk* meshChunk;   // +0xb8
    int pad2[(0x130 - 0xbc) / 4];
};

class ClothDescription {
public:
    ~ClothDescription();
};

class ClothSimObject {
public:
    virtual ~ClothSimObject();
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();
    virtual ~ObjectNodeClothBlueprint();
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    std::wstring w130;
    std::wstring w14C;
    std::wstring w168;
    char b184;
    char pad185[3];
    int pad188[2];
    ClothDescription* clothDesc;
    ClothSimObject* sim;
    int i190;

    void* CookClothMesh(void* meshData, void* points, void* indices);
};
}

// FUNCTION: 0x00597B20
void* GraphicsStructures::ObjectNodeClothBlueprint::CookClothMesh(void* meshData, void* points, void* indices)
{
    float tol = 0.0001f;
    Physics::ClothMeshPrototype proto(tol);
    proto.unk04 = this->meshChunk->unk4c;
    void* elements = this->meshChunk->vertexData;
    proto.stride0c = GraphicsStructures::GetVertexStride(elements);
    proto.unk14 = this->meshChunk->unk38;
    proto.count08 = this->meshChunk->unk2c / 3;
    proto.unk10 = (this->meshChunk->unk34 != 0) ? 4 : 2;
    proto.unk18 = this->meshChunk->unk3c;

    Range* pts = (Range*)points;
    int n;
    if (pts->first == 0 || (n = (pts->last - pts->first) >> 2) == 0) {
        proto.points28 = 0;
    } else {
        proto.unk20 = 4;
        if (!((unsigned)n > 0u)) {
            _invalid_parameter_noinfo();
        }
        proto.points28 = pts->first;
    }

    Range* ind = (Range*)indices;
    int m;
    if (ind->first == 0 || (m = (ind->last - ind->first) >> 2) == 0) {
        proto.indices2c = 0;
    } else {
        proto.unk24 = 4;
        if (!((unsigned)m > 0u)) {
            _invalid_parameter_noinfo();
        }
        proto.indices2c = ind->first;
    }
    proto.unk30 = 0;
    int k;
    if (ind->first == 0 || (k = (ind->last - ind->first) >> 2) == 0) {
        proto.flags1c = proto.flags1c & 0xfffffeff;
    } else {
        proto.flags1c = proto.flags1c | 0x100;
    }

    Physics::MemoryStream* stream = new Physics::MemoryStream();
    if (stream == 0) return 0;
    {
        bool ok = Physics::PhysicsManager::Get()->CookClothMesh(&proto, stream);
        if (!ok) {
            delete stream;
            stream = 0;
        }
    }
    return stream;
}
