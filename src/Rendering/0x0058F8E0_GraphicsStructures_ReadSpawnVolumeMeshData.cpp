#include "GraphicsStructures/SpawnVolume.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the partial sibling declarations bundled with the reader headers.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef ImageView
#undef TemplateView
namespace Gff4 {
unsigned short ReadUInt16At(unsigned char* base, int offset);

// stand-in body (copied from its matched file) so the compiler sees the list does not escape
void* StructReader::MakeListReader(void* valueRef, void* result)
{
    unsigned int local_8[2];
    if (result != 0) {
        unsigned int idx = *(unsigned int*)((char*)*(void**)((char*)result + 8) + (unsigned int)dataPtr);
        if (idx != 0xffffffff) {
            char* base = *(char**)GetQword_0x0(local_8);
            unsigned int off = *(unsigned int*)(base + 0x18);
            char* data = base + off;
            StructListReader* vr = (StructListReader*)valueRef;
            vr->offset = idx;
            vr->data = (unsigned char*)data;
            return valueRef;
        }
    }
    unsigned int* vr = (unsigned int*)valueRef;
    vr[0] = 0;
    vr[1] = 0xffffffff;
    return valueRef;
}
}

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    Vector4f* SetFromVector3W(void* xyz, float w);
    float x, y, z, w;
};
}

class Vector3 {
public:
    Vector3* FromVector4Homogeneous(Math::Vector4f* v);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
};
}

namespace GraphicsStructures {
struct TriangleIndices16 {
    unsigned short a, b, c;
};
}

extern GraphicsStructures::TriangleIndices16 DAT_00c1ef64;

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int n);
    __forceinline T& operator[](unsigned int i)
    {
        if (first != 0 && i < size())
            return first[i];
        return DAT_00c1ef64;
    }
    __forceinline unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace GraphicsStructures {

template<class T> class Array {
public:
    void SetSize(unsigned int count);
    T* data;
    unsigned int size;
    unsigned int capacity;
};



struct SpawnVolumeMesh : public SpawnVolume {
    virtual void Sample();
    Array<Math::Vector4f> vertices;
    Array<Math::Vector4f> normals;
    std::vector<TriangleIndices16> triangles;
};

// FUNCTION: 0x0058F8E0
bool __stdcall ReadSpawnVolumeMeshData(Gff4::StructReader* reader, SpawnVolumeMesh* mesh)
{
    Math::Vector4f buf;
    Math::Vector4f v4;
    Gff4::StructListReader list;

    unsigned int count;
    unsigned char isTris;
    {
        unsigned int defCount = 0;
        void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x181d);
        count = reader->ReadDword((unsigned int*)field, &defCount);
    }
    {
        unsigned char defTris = 0;
        void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x1818);
        isTris = reader->ReadByte(field, &defTris);
    }
    if (isTris) {
        unsigned int numTris = count / 3;
        mesh->triangles.resize(numTris);
        reader->MakeListReader(&list, ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(8));
        if (numTris > 0) {
            unsigned int i = 0;
            do {
                TriangleIndices16& t = mesh->triangles[i];
                t.a = Gff4::ReadUInt16At((unsigned char*)list.data, list.offset + i * 6 + 4);
                t.b = Gff4::ReadUInt16At((unsigned char*)list.data, list.offset + i * 6 + 6);
                t.c = Gff4::ReadUInt16At((unsigned char*)list.data, list.offset + i * 6 + 8);
            } while (++i < numTris);
        }
    }
    else {
        ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)&mesh->vertices;
        mesh->vertices.SetSize(count);
        reader->MakeListReader(&list, ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x10));
        for (unsigned int i = 0; i < count; i++) {
            Gff4::CopyFloatVector3(&buf.x, list.data, list.offset + i * 0x10 + 4);
            ((Vector3*)arr->At(i))->FromVector4Homogeneous(v4.SetFromVector3W(&buf, 0.0f));
        }
    }
    return true;
}

}
