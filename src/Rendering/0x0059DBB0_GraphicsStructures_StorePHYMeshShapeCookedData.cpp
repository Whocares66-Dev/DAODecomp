#include <vector>

namespace Physics {
class MemoryReadStream {
public:
    virtual ~MemoryReadStream() {}
    const void* data;
    int pad8;
    unsigned int size;
};
class MemoryStream {
public:
    virtual ~MemoryStream();
    MemoryReadStream MakeReadStream();
};
}

namespace Gff4 {
class FlatFile {
public:
    unsigned int AppendByteArray(unsigned int count, const void* src);
};
class FlatRef {
public:
    FlatFile* file;
    void SetOffsetFieldById(int fieldId, unsigned int offset);
};
}

class GraphicsStructures {
public:
    float position[3];
    float texcoord[4];
    unsigned int colour;
    char pad0[0x5c - 0x20];
    std::vector<unsigned int> vecA;
    std::vector<unsigned int> vecB;
    char pad1[0x9c - 0x7c];
    bool flagA;
    bool flagB;

    Physics::MemoryStream* CookPHYMeshShape(void* vertices, void* indices, bool convex, int heightFieldAxis, float heightFieldExtent);
    void StorePHYMeshShapeCookedData(void* node, Gff4::FlatRef* out);
};

static __forceinline unsigned int AppendRS(Gff4::FlatFile* f, const Physics::MemoryReadStream& rs)
{
    return f->AppendByteArray(rs.size, rs.data);
}

// FUNCTION: 0x0059DBB0
void GraphicsStructures::StorePHYMeshShapeCookedData(void* node, Gff4::FlatRef* out)
{
    if (flagB && flagA) {
        Physics::MemoryStream* s = CookPHYMeshShape(&vecA, &vecB, true, 0, 0.0f);
        if (s) {
            Physics::MemoryReadStream rs = s->MakeReadStream();
            Gff4::FlatFile* f = out->file;
            unsigned int offset = f->AppendByteArray(rs.size, rs.data);
            out->SetOffsetFieldById(0x17bd, offset);
            delete s;
        }
    }
    vecA.clear();
    vecB.clear();
    flagA = false;
    flagB = false;
}
