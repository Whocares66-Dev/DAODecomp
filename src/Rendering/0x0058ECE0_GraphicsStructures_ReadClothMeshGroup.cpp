#include "GraphicsStructures/VertexElement.h"
#define wstring MeshWString
#define AABB ChunkAABB
#define CollisionObject ChunkCollisionObject
#include "GraphicsStructures/MeshChunk.h"
#undef CollisionObject
#undef AABB
#undef wstring
#define Vector4f BoxVector4f
#include "Math/AABB.h"
#undef Vector4f
#define Vector4f CastVector4f
#include "CastRecord.h"
#undef Vector4f
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
// Each reader header supplies private views of its companion types.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define wstring ReaderWString
#define Field ReaderField
#define TemplateView ReaderTemplateView
#define ListReader ReaderListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef TemplateView
#undef Field
#undef wstring

__forceinline Math::Sphere::~Sphere() {}
__forceinline Math::CollisionObject::~CollisionObject() {}
__forceinline Math::AABB::AABB()
    : min(BoxVector4f::ZeroXYZ), max(BoxVector4f::ZeroXYZ), center(BoxVector4f::ZeroXYZ) {}

namespace std {
template <class T> struct vector {
    int pad;
    T *first, *last, *end;
    void push_back(const T &);
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    void pop_back() { --last; }
};
} // namespace std
namespace Gff4 {
struct BlobRef {
    char *base;
    unsigned offset;
};
}

namespace Gff4 {
void* StructReader::MakeListReader(void* out, void* valueRef) {
    Field* field = static_cast<Field*>(valueRef);
    BlobRef& ref = *static_cast<BlobRef*>(out);
    if (field) {
        unsigned offset = *reinterpret_cast<unsigned *>(dataPtr + field->unk08);
        if (offset != (unsigned)-1) {
            unsigned words[2];
            char *image = reinterpret_cast<char *>(*GetQword_0x0(words));
            ref.base = image + *reinterpret_cast<int *>(image + 0x18);
            ref.offset = offset;
            return out;
        }
    }
    ref.base = 0;
    ref.offset = (unsigned)-1;
    return out;
}
} // namespace Gff4

namespace Gff4 {
unsigned ReadDwordAt(void *, unsigned);
unsigned StructReader::ReadDword(unsigned *rawField, unsigned *fallback) {
    Field* field = reinterpret_cast<Field*>(rawField);
    if (field) {
        unsigned view[2];
        unsigned *data = GetQword_0x0(view);
        char *base = reinterpret_cast<char *>(*data);
        base = reinterpret_cast<char *>(*reinterpret_cast<int *>(base + 0x18) + *data);
        return ReadDwordAt(base, field->unk08 + (unsigned)dataPtr - (unsigned)base);
    }
    return *fallback;
}
} // namespace Gff4
inline void* operator new(size_t, unsigned* storage) throw() { return storage; }

namespace Cloth {
using namespace ::GraphicsStructures;
class GraphicsStructures {
  public:
    struct ObjectNodeClothBlueprint {
        char pad[0x18c];
        MeshChunk *chunk;
    };
    char pad[0x10];
    std::vector<unsigned> stack;
    bool ReadClothMeshGroup(Gff4::StructReader *, ObjectNodeClothBlueprint *);
};
__forceinline void* FindField(Gff4::StructReader& reader, unsigned id) {
    Gff4::TemplateView view;
    return reinterpret_cast<Gff4::TemplateView*>(reader.GetTemplateView(&view))->FindFieldById(id);
}
namespace ClothMath {
struct Vector4f : Math::Vector4f {
    Vector4f() : Math::Vector4f(0) {}
    Vector4f* NormalizeW();
    Vector4f& operator=(const Vector4f& r) {
        x = r.x; y = r.y; z = r.z; w = r.w;
        return *this;
    }
};
}

__forceinline unsigned ReadUInt(Gff4::StructReader &reader, unsigned id, const unsigned& fallback = 0) {
    unsigned *field = static_cast<unsigned*>(FindField(reader, id));
    return reader.ReadDword(field, const_cast<unsigned*>(&fallback));
}
// MSVC passes the string result as the first output argument.
typedef std::wstring (Gff4::StructReader::*ReadStringResult)(unsigned, const std::wstring&);
template<class T> struct __declspec(align(16)) BoundsStorage {
    unsigned words[sizeof(T)/sizeof(unsigned)];
    __forceinline BoundsStorage() { new (words) T; }
    __forceinline ~BoundsStorage() { get().T::~T(); }
    T& get() { return *reinterpret_cast<T*>(words); }
};
// FUNCTION: 0x0058ECE0
bool GraphicsStructures::ReadClothMeshGroup(Gff4::StructReader *reader,
                                            ObjectNodeClothBlueprint *blueprint) {
    stack.push_back(14);
    std::vector<unsigned> *fields = &stack;
    MeshChunk *mesh = new MeshChunk;
    if (!mesh)
        return false;
    blueprint->chunk = mesh;
    const ReadStringResult readName = reinterpret_cast<ReadStringResult>(&Gff4::StructReader::ReadWStringById);
    reinterpret_cast<std::wstring&>(mesh->name) = (reader->*readName)(6000, std::wstring());
    mesh->vertexSize = ReadUInt(*reader, 8000);
    mesh->vertexCount = mesh->unk28 = ReadUInt(*reader, 8001);
    mesh->indexCount = ReadUInt(*reader, 8002);
    mesh->unk30 = ReadUInt(*reader, 8003);
    mesh->indexFormat = ReadUInt(*reader, 8004);
    {
        Gff4::BlobRef indices;
        reader->MakeListReader(&indices, FindField(*reader, 8022));
        Gff4::BlobRef vertices;
        reader->MakeListReader(&vertices, FindField(*reader, 8023));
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
    Gff4::StructReader bounds = reader->GetStructField(static_cast<Gff4::ReaderField*>(FindField(*reader, 8020)));
    BoundsStorage<Math::AABB> boxStorage;
    Math::AABB& box = boxStorage.get();
    BoundsStorage<Math::Sphere> sphereStorage;
    Math::Sphere& sphere = sphereStorage.get();
    {
        __declspec(align(16)) ClothMath::Vector4f v;
        v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
        v.w = 1.0f;
        __declspec(align(16)) ClothMath::Vector4f out;
        bounds.ReadFloatVector4(&out, FindField(bounds, 8017), &v.x);
        v = out;
        v.NormalizeW();
        *(__m128 *)&box.min = *(__m128 *)&v;
    }
    {
        __declspec(align(16)) ClothMath::Vector4f v;
        v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
        v.w = 1.0f;
        __declspec(align(16)) ClothMath::Vector4f out;
        bounds.ReadFloatVector4(&out, FindField(bounds, 8018), &v.x);
        v = out;
        v.NormalizeW();
        *(__m128 *)&box.max = *(__m128 *)&v;
    }
    {
        __declspec(align(16)) ClothMath::Vector4f v;
        v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
        v.w = 1.0f;
        __declspec(align(16)) ClothMath::Vector4f out;
        bounds.ReadFloatVector4(&out, FindField(bounds, 8019), &v.x);
        sphere.SetCenterRadius(&out);
    }
    mesh->SetBounds(&sphere, &box);
    Gff4::ListReader list;
    reader->ReadList(&list, FindField(*reader, 8025));
    const unsigned count = list.base ? *(unsigned *)list.base : 0;
    VertexElement *elements = new VertexElement[count];
    mesh->vertexElements = elements;
    unsigned i = 0;
    if (count > 0) {
        do {
            VertexElement *element = &mesh->vertexElements[i];
            Gff4::ListStructReader elementReader = list.GetStructElement(i);
            Gff4::StructReader& item = reinterpret_cast<Gff4::StructReader&>(elementReader);
            element->stream = ReadUInt(item, 8026);
            element->unk4 = ReadUInt(item, 8027);
            element->unk8 = ReadUInt(item, 8028);
            element->usage = ReadUInt(item, 8029);
            element->usageIndex = ReadUInt(item, 8030);
            element->unk14 = ReadUInt(item, 8031);
            ++i;
        } while (i < count);
    }
    if (!fields->empty())
        fields->pop_back();
    return true;
}



}
