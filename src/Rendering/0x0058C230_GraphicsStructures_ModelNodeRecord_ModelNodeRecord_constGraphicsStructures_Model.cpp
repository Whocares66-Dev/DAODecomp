namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const VectorUA4f& src);
    int pad[4];
};
}

namespace GraphicsStructures {
class ModelNodeRecord {
public:
    ModelNodeRecord(const ModelNodeRecord& other);
    int unk0;
    int unk4;
    std::wstring name;
    int unk24;
    Math::VectorUA4f vec;
};
}

// FUNCTION: 0x0058C230
GraphicsStructures::ModelNodeRecord::ModelNodeRecord(const GraphicsStructures::ModelNodeRecord& other)
    : unk0(other.unk0), unk4(other.unk4), name(other.name), unk24(other.unk24), vec(other.vec)
{
}
