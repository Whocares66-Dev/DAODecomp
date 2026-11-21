#pragma once
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0; T* first; T* last; int unk1;
    T* operator[](unsigned int index);
    int size() const { return first == 0 ? 0 : (int)(last - first); }
};
}
namespace std {
struct wstring {
    int raw[7];
    wstring(); wstring(const wstring&); ~wstring();
    wstring& operator=(const wstring&);
};
template<class T> struct vector : ECBase::ECDynArray<T> {
    vector(); vector(unsigned int); vector(const vector&); ~vector();
    vector& operator=(const vector&);
    __declspec(noalias) void push_back(const T&);
};
}
namespace Gff4 {
struct ListReader;
struct TemplateView {
    void* unk0; unsigned unk4; void* unk8; unsigned unkC;
    void* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    void* unk0; unsigned unk4; unsigned unk8; void* dataPtr;
    TemplateView GetTemplateView();
    ListReader ReadList(void* field);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
struct ListReader {
    unsigned int* countPtr; void* unk4; unsigned unk8; unsigned unkC;
    unsigned size() const { return countPtr ? *countPtr : 0; }
    StructReader GetStructElement(unsigned int index);
};
}
class MapTrailPoint {
public:
    MapTrailPoint();
    __declspec(noalias) virtual ~MapTrailPoint();
    float x; float y;
    __declspec(noalias) void LoadFromResource(Gff4::StructReader* resourceStruct);
};
class MapTrail {
public:
    virtual ~MapTrail();
    void* operator=(void* other);
    bool GetPoint(unsigned int index, void* outPoint);
    MapTrail();
    MapTrail(const MapTrail& other);
    void LoadFromResource(Gff4::StructReader* resourceStruct);
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
};
