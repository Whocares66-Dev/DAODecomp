namespace std {
struct wstring {
    int raw[7];   // 0x1C bytes
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};

template<class T>
struct vector {
    int raw[4];   // 0x10 bytes
    __declspec(noalias) void push_back(const T& val);
};
}

namespace Gff4 {
struct ListReader;

struct TemplateView {
    void* unk0;
    unsigned unk4;
    void* unk8;
    unsigned unkC;
    void* FindFieldById(unsigned int fieldId);
};

struct StructReader {
    void* unk0;
    unsigned unk4;
    unsigned unk8;
    void* dataPtr;
    TemplateView GetTemplateView();
    ListReader ReadList(void* field);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};

struct ListReader {
    unsigned int* countPtr;
    void* unk4;
    unsigned unk8;
    unsigned unkC;

    unsigned size() const { return countPtr ? *countPtr : 0; }
    StructReader GetStructElement(unsigned int index);
};
}

class MapTrailPoint {
public:
    MapTrailPoint();
    __declspec(noalias) virtual ~MapTrailPoint();
    float x;
    float y;
    __declspec(noalias) void LoadFromResource(Gff4::StructReader* resourceStruct);
};

MapTrailPoint::MapTrailPoint() {}

class MapTrail {
public:
    virtual ~MapTrail();
    std::wstring primaryPinTag;        // +0x04
    std::wstring secondPinTag;         // +0x20
    std::vector<MapTrailPoint> points; // +0x3C
    void LoadFromResource(Gff4::StructReader* resourceStruct);
};

// FUNCTION: 0x0080DEB0
void MapTrail::LoadFromResource(Gff4::StructReader* resourceStruct)
{
    Gff4::StructReader* reader = resourceStruct;
    primaryPinTag = reader->ReadWStringById(0x5dcf, std::wstring());
    secondPinTag = reader->ReadWStringById(0x5dd0, std::wstring());

    Gff4::ListReader list = reader->ReadList(reader->GetTemplateView().FindFieldById(0x5dd1));
    for (unsigned int i = 0; i < list.size(); ++i) {
        Gff4::StructReader s = list.GetStructElement(i);
        MapTrailPoint p;
        p.LoadFromResource(&s);
        points.push_back(p);
    }
}
