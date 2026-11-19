namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeTerrainBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeTerrainBlueprint();
    virtual ~ObjectNodeTerrainBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
private:
    int pad0[75];
    std::wstring name0;
    std::wstring name1;
    std::wstring name2;
};
}

// FUNCTION: 0x0058C4E0
GraphicsStructures::ObjectNodeTerrainBlueprint::~ObjectNodeTerrainBlueprint()
{
}
