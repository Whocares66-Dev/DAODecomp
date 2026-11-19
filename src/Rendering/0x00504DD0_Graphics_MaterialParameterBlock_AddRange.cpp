struct MaterialRangeEntry {
    unsigned char vertexStage;
    unsigned char floatFlag;
    unsigned char pad2;
    unsigned char pad3;
    unsigned int slotOffset;
    unsigned int startRegister;
    unsigned int count;
};

namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
private:
    int pad[4];
};
}

namespace Graphics {
class MaterialParameterBlock {
public:
    void AddRange(unsigned int slotOffset, unsigned int startRegister, unsigned int count, unsigned char floatFlag, unsigned char vertexStage);
private:
    std::vector<MaterialRangeEntry> ranges;
};
}

// FUNCTION: 0x00504DD0
void Graphics::MaterialParameterBlock::AddRange(unsigned int slotOffset, unsigned int startRegister, unsigned int count, unsigned char floatFlag, unsigned char vertexStage)
{
    MaterialRangeEntry e;
    e.slotOffset = slotOffset;
    e.startRegister = startRegister;
    e.count = count;
    e.vertexStage = vertexStage;
    e.floatFlag = floatFlag;
    ranges.push_back(e);
}
