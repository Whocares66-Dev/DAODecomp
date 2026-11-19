namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class ShapeData {
public:
    int pad0[2];
    std::wstring name;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeName(void* wideName);
private:
    int pad0[8];
    ShapeData* unk20;
};
}

// FUNCTION: 0x005AF580
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeName(void* wideName)
{
    if (unk20 != 0) {
        std::wstring s((const wchar_t*)wideName);
        ShapeData* shape = unk20;
        shape->name = s;
    }
}
