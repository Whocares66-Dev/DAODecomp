namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer();
    int pad[2];
};
}

namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace GraphicsStructures {
class PHYBuilder {
public:
    virtual ~PHYBuilder() {}
};

class PHYToBlueprintBuilder : public PHYBuilder {
public:
    PHYToBlueprintBuilder();
    virtual ~PHYToBlueprintBuilder();
private:
    Multithreading::SynchSafePointer data;
    std::vector<unsigned int> list;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
};
}

// FUNCTION: 0x005B03A0
GraphicsStructures::PHYToBlueprintBuilder::PHYToBlueprintBuilder() : data((void*)0), list(0)
{
    unk24 = -1;
    unk2C = -1;
    unk1C = 0;
    unk20 = 0;
    unk28 = 0;
}
