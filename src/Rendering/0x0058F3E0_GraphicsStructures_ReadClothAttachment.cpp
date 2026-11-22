#include <string.h>
#include "Math/VectorUA4f.h"
#include <string>
// StructReader's local string layout overlaps the SDK's complete string type.
#define std StructReaderStringLayout
#include "Gff4/StructReader.h"
#undef std

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

namespace std {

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
    int view[4];
    void* f = r->GetTemplateView(view)->FindFieldById(id);
    return r->ReadDword((unsigned*)f, const_cast<unsigned*>(&def));
}

__forceinline unsigned char ReadByte(Gff4::StructReader* r, unsigned id, const unsigned char& def)
{
    int view[4];
    void* f = r->GetTemplateView(view)->FindFieldById(id);
    return r->ReadByte(f, const_cast<unsigned char*>(&def));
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
        typedef std::wstring (Gff4::StructReader::*StringReader)(unsigned, const std::wstring&);
        att.name = (reader->*reinterpret_cast<StringReader>(&Gff4::StructReader::ReadWStringById))(0x1855, std::wstring());
        if (att.type == 3) {
            att.dword = ReadUnsigned(reader, 0x1856, 0);
            {
                Vector3 def;
                def.x = 0.0;
                def.y = 0.0;
                def.z = 0.0;
                Gff4::Float3 v;
                int view[4];
                reader->ReadFloatVector3(&v,
                    reader->GetTemplateView(view)->FindFieldById(0x1857),
                    (float*)&def);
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
