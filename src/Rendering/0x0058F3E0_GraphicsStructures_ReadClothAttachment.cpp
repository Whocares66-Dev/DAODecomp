#include <string.h>
#include "Math/VectorUA4f.h"
#include "Gff4/TemplateView.h"

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T&);
    unsigned size() const { return first == 0 ? 0 : last - first; }
    void pop_back() { if (size()) --last; }
};
}

namespace Gff4 {
struct __declspec(align(16)) Float3 {
    float x, y, z;
};

// These readers return their values through compiler-generated output pointers.
class StructReader {
public:
    TemplateView GetTemplateView();
    unsigned ReadDword(void*, const unsigned&);
    unsigned char ReadByte(void*, const unsigned char&);
    std::wstring ReadWStringById(unsigned, const std::wstring&);
    Float3 ReadFloatVector3(const void*, const Float3&);
};
}

class GraphicsStructures {
public:
    struct ClothAttachment {
        unsigned type, flags;
        std::wstring name;
        unsigned dword;
        float x, y, z, w;
    };

    int pad0[4];
    std::vector<unsigned> indices;
    bool ReadClothAttachment(Gff4::StructReader* reader, void* clothBlueprint);
};

__forceinline unsigned ReadUnsigned(Gff4::StructReader* r, unsigned id, const unsigned& def)
{
    void* f = r->GetTemplateView().FindFieldById(id);
    return r->ReadDword(f, def);
}

__forceinline unsigned char ReadByte(Gff4::StructReader* r, unsigned id, const unsigned char& def)
{
    void* f = r->GetTemplateView().FindFieldById(id);
    return r->ReadByte(f, def);
}

struct __declspec(align(16)) Vector3 { float x, y, z; };
struct __declspec(align(16)) Vector4 { float x, y, z, w; };

// FUNCTION: 0x0058F3E0
bool GraphicsStructures::ReadClothAttachment(Gff4::StructReader* reader, void* clothBlueprint)
{
    void* bp = clothBlueprint;
    indices.push_back(15);
    ClothAttachment att;
    memset(&att, 0, 56);
    att.type = ReadUnsigned(reader, 0x1851, 0);
    att.flags |= ReadByte(reader, 0x1853, 0) != 0;
    att.flags |= ReadByte(reader, 0x1854, 0) ? 2 : 0;
    if (att.type == 2 || att.type == 3) {
        att.name = reader->ReadWStringById(0x1855, std::wstring());
        if (att.type == 3) {
            att.dword = ReadUnsigned(reader, 0x1856, 0);
            {
                Vector3 def;
                def.x = 0.0;
                def.y = 0.0;
                def.z = 0.0;
                Gff4::Float3 v = reader->ReadFloatVector3(
                    reader->GetTemplateView().FindFieldById(0x1857),
                    *(Gff4::Float3*)&def);
                Vector4 pos;
                pos.x = v.x;
                pos.y = v.y;
                pos.z = v.z;
                pos.w = 1.0;
                ((Math::VectorUA4f*)&att.x)->Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f*)&pos);
            }
        }
    }
    void* owner = *(void**)((char*)bp + 0x188);
    ((std::vector<ClothAttachment>*)((char*)owner + 0xd8))->push_back(att);
    indices.pop_back();
    return true;
}
