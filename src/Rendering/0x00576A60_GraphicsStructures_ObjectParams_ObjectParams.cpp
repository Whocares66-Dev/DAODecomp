// Candidate for 0x00576A60 GraphicsStructures::ObjectParams::~ObjectParams.

class MeshLightmapRecord;

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};

template <class T>
struct vector {
    int pad[3];
    ~vector();
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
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

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
}
