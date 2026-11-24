#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
class MeshLightmapRecord;

namespace std {


template <class T>
struct vector {
    int pad[3];
    vector(unsigned int count);
    vector(const vector& other);
    ~vector();
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    ObjectParams();
    ObjectParams(const ObjectParams& source);
    ~ObjectParams();
    std::wstring name0;          // +0x00
    std::wstring name1;          // +0x1c
    int unk38;                   // +0x38
    int unk3C;                   // +0x3c
    int unk40;                   // +0x40
    std::wstring name44;         // +0x44
    std::wstring name60;         // +0x60
    std::vector<MeshLightmapRecord> list7C;  // +0x7c
};
}

// FUNCTION: 0x00576E90
GraphicsStructures::ObjectParams::ObjectParams(const ObjectParams& source)
    : name0(source.name0), name1(source.name1), unk38(source.unk38), unk3C(source.unk3C),
      unk40(source.unk40), name44(source.name44), name60(source.name60), list7C(source.list7C)
{
}
