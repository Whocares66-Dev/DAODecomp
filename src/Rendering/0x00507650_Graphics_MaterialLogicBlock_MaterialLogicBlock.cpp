namespace std {
template<class T>
struct vector {
    vector(int allocator);
    ~vector();
    int pad[4];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialLogicBlock : public IMemoryFootprint {
public:
    std::vector<unsigned int> items;  // at +4
    void* technique14;
    bool flag18;
    int unk1C;
    MaterialLogicBlock();
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x00507650
Graphics::MaterialLogicBlock::MaterialLogicBlock() : items(0)
{
    unk1C = 0;
    technique14 = 0;
    flag18 = true;
}
