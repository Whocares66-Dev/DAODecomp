// Candidate for 0x00576F40 GraphicsStructures::ObjectParams::operator=.

class MeshLightmapRecord;

namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};

template <class T>
struct vector {
    int pad[3];
    vector& operator=(const vector& other);
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    void* operator=(void* source);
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

// FUNCTION: 0x00576F40
void* GraphicsStructures::ObjectParams::operator=(void* source)
{
    GraphicsStructures::ObjectParams* src = (GraphicsStructures::ObjectParams*)source;
    name0 = src->name0;
    name1 = src->name1;
    unk38 = src->unk38;
    unk3C = src->unk3C;
    unk40 = src->unk40;
    name44 = src->name44;
    name60 = src->name60;
    list7C = src->list7C;
    return this;
}
