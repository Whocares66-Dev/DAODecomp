#include <string.h>
#include <new>
#include "Graphics/IMemoryFootprint.h"
#include <xmmintrin.h>
namespace std {
struct wstring {
    int p[7];
    wstring();
    ~wstring();
    wstring &operator=(const wstring &);
};
template <class T> struct vector {
    int pad;
    T *first, *last, *end;
    void push_back(const T &);
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    void pop_back() { --last; }
};
} // namespace std
namespace Math {
struct Vector4f;
}
namespace Gff4 {
struct Field {
    unsigned id;
    unsigned short type, flags;
    unsigned offset;
};
struct TemplateView {
    void *image;
    unsigned imageSize;
    void *record;
    Field *fields;
    Field *FindFieldById(unsigned);
};
struct BlobRef {
    char *base;
    unsigned offset;
};
struct ListReader;
struct StructReader {
    char *image;
    unsigned imageSize, typeIndex;
    char *dataPtr;
    unsigned *GetQword_0x0(unsigned *);
    TemplateView GetTemplateView();
    unsigned ReadDword(Field *, const unsigned *);
    std::wstring ReadWStringById(unsigned, const std::wstring &);
    BlobRef MakeListReader(Field *);
    StructReader GetStructField(Field *);
    ListReader ReadList(Field *);
    void *ReadFloatVector4(void *, Field *, float *);
};
struct ListReader {
    char *base;
    char *image;
    unsigned imageSize, typeIndex;
    StructReader GetStructElement(unsigned);
};
} // namespace Gff4
namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f *NormalizeW();
    Vector4f &operator=(const Vector4f &r) {
        x = r.x;
        y = r.y;
        z = r.z;
        w = r.w;
        return *this;
    }
};
class __declspec(align(16)) AABB {
  public:
    virtual ~AABB() {}
    int pad[0x43];
    Vector4f min, max, unk130;
    AABB() {
        min.x = 0.0;
        min.y = 0.0;
        min.z = 0.0;
        max.x = 0.0;
        max.y = 0.0;
        max.z = 0.0;
        unk130.x = 0.0;
        unk130.y = 0.0;
        unk130.z = 0.0;
    }
};
class __declspec(align(16)) Sphere {
  public:
    virtual ~Sphere() {}
    Sphere();
    int pad[11];
    void SetCenterRadius(const void *);
};
} // namespace Math

namespace Gff4 {
BlobRef StructReader::MakeListReader(Field *field) {
    BlobRef ref;
    if (field) {
        unsigned offset = *reinterpret_cast<unsigned *>(dataPtr + field->offset);
        if (offset != (unsigned)-1) {
            unsigned words[2];
            char *image = reinterpret_cast<char *>(*GetQword_0x0(words));
            ref.base = image + *reinterpret_cast<int *>(image + 0x18);
            ref.offset = offset;
            return ref;
        }
    }
    ref.base = 0;
    ref.offset = (unsigned)-1;
    return ref;
}
} // namespace Gff4

namespace Gff4 {
unsigned ReadDwordAt(void *, unsigned);
unsigned StructReader::ReadDword(Field *field, const unsigned *fallback) {
    if (field) {
        unsigned view[2];
        unsigned *data = GetQword_0x0(view);
        char *base = reinterpret_cast<char *>(*data);
        base = reinterpret_cast<char *>(*reinterpret_cast<int *>(base + 0x18) + *data);
        return ReadDwordAt(base, field->offset + (unsigned)dataPtr - (unsigned)base);
    }
    return *fallback;
}
} // namespace Gff4
class GraphicsStructures {
  public:
    struct VertexElement {
        unsigned stream, offset, type, method, usage, usageIndex;
        VertexElement();
    };
    struct MeshChunk : Graphics::IMemoryFootprint {
        virtual ~MeshChunk();
        virtual void GetMemoryFootprint(int *, int *);
        std::wstring name;
        VertexElement *vertexElements;
        unsigned vertexSize, unk28, indexCount, unk30, indexFormat;
        void *indexData;
        void *vertexData;
        char pad40[12];
        unsigned vertexCount;
        char rest[0x190];
        MeshChunk();
        void SetBounds(const Math::Sphere *, const Math::AABB *);
    };
    struct ObjectNodeClothBlueprint {
        char pad[0x18c];
        MeshChunk *chunk;
    };
    char pad[0x10];
    std::vector<unsigned> stack;
    bool ReadClothMeshGroup(Gff4::StructReader *, ObjectNodeClothBlueprint *);
};
__forceinline unsigned ReadUInt(Gff4::StructReader &reader, unsigned id, const unsigned &fallback = 0) {
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &fallback);
}
// FUNCTION: 0x0058ECE0
bool GraphicsStructures::ReadClothMeshGroup(Gff4::StructReader *reader,
                                            ObjectNodeClothBlueprint *blueprint) {
    stack.push_back(14);
    std::vector<unsigned> *fields = &stack;
    MeshChunk *mesh = new MeshChunk;
    if (!mesh)
        return false;
    blueprint->chunk = mesh;
    mesh->name = reader->ReadWStringById(6000, std::wstring());
    mesh->vertexSize = ReadUInt(*reader, 8000);
    mesh->vertexCount = mesh->unk28 = ReadUInt(*reader, 8001);
    mesh->indexCount = ReadUInt(*reader, 8002);
    mesh->unk30 = ReadUInt(*reader, 8003);
    mesh->indexFormat = ReadUInt(*reader, 8004);
    {
        Gff4::BlobRef indices = reader->MakeListReader(reader->GetTemplateView().FindFieldById(8022));
        Gff4::BlobRef vertices = reader->MakeListReader(reader->GetTemplateView().FindFieldById(8023));
        unsigned size;
        if (indices.base && indices.offset != -1)
            size = *(unsigned *)(indices.base + indices.offset);
        else
            size = 0;
        mesh->indexData = ::operator new(size);
        memcpy(mesh->indexData, indices.base + indices.offset + 4, size);
        size =
            vertices.base && vertices.offset != -1 ? *(unsigned *)(vertices.base + vertices.offset) : 0;
        mesh->vertexData = ::operator new(size);
        memcpy(mesh->vertexData, vertices.base + vertices.offset + 4, size);
    }
    Gff4::StructReader bounds = reader->GetStructField(reader->GetTemplateView().FindFieldById(8020));
    Math::AABB box;
    Math::Sphere sphere;
    {
        __declspec(align(16)) Math::Vector4f v = {0, 0, 0, 1};
        __declspec(align(16)) Math::Vector4f out;
        bounds.ReadFloatVector4(&out, bounds.GetTemplateView().FindFieldById(8017), &v.x);
        v = out;
        v.NormalizeW();
        *(__m128 *)&box.min = *(__m128 *)&v;
    }
    {
        __declspec(align(16)) Math::Vector4f v = {0, 0, 0, 1};
        __declspec(align(16)) Math::Vector4f out;
        bounds.ReadFloatVector4(&out, bounds.GetTemplateView().FindFieldById(8018), &v.x);
        v = out;
        v.NormalizeW();
        *(__m128 *)&box.max = *(__m128 *)&v;
    }
    {
        __declspec(align(16)) Math::Vector4f v = {0, 0, 0, 1};
        __declspec(align(16)) Math::Vector4f out;
        bounds.ReadFloatVector4(&out, bounds.GetTemplateView().FindFieldById(8019), &v.x);
        sphere.SetCenterRadius(&out);
    }
    mesh->SetBounds(&sphere, &box);
    Gff4::ListReader list = reader->ReadList(reader->GetTemplateView().FindFieldById(8025));
    const unsigned count = list.base ? *(unsigned *)list.base : 0;
    VertexElement *elements = new VertexElement[count];
    mesh->vertexElements = elements;
    unsigned i = 0;
    if (count > 0) {
        do {
            VertexElement *element = &mesh->vertexElements[i];
            Gff4::StructReader item = list.GetStructElement(i);
            element->stream = ReadUInt(item, 8026);
            element->offset = ReadUInt(item, 8027);
            element->type = ReadUInt(item, 8028);
            element->method = ReadUInt(item, 8029);
            element->usage = ReadUInt(item, 8030);
            element->usageIndex = ReadUInt(item, 8031);
            ++i;
        } while (i < count);
    }
    if (!fields->empty())
        fields->pop_back();
    return true;
}


