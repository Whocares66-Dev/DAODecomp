namespace Multithreading {
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class ResourceHandle {
public:
    void operator=(const Multithreading::SynchSafePointer& p);
private:
    int unk0;
    int unk4;
};

class Stub {
public:
    int* GetDword_0x0();
};

namespace std {
template<class T> class vector {
public:
    void push_back(T v);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetBlueprint(Multithreading::SynchSafePointer bp, int unused);
private:
    char pad0[4];
    ResourceHandle data;
    std::vector<unsigned int> list;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
};
}

// FUNCTION: 0x005B0420
void GraphicsStructures::PHYToBlueprintBuilder::SetBlueprint(Multithreading::SynchSafePointer bp, int unused)
{
    data = bp;
    if (((Stub*)&data)->GetDword_0x0()[0x44 / 4] != 0) {
        list.push_back((unsigned int)((char*)((Stub*)&data)->GetDword_0x0() + 0x44));
    }
}
