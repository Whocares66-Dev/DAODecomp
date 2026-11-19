namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    int pad0[7];
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
namespace Morph {
class NodeInfo : public Graphics::IMemoryFootprint {
public:
    virtual ~NodeInfo();
    virtual void GetMemoryFootprint(int* a, int* b);
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    int unk14;
    int unk18;
    bool unk1C;
    int unk20;
};
}
}

// FUNCTION: 0x005695D0
template<> std::pair<const std::wstring, GraphicsStructures::Morph::NodeInfo>::pair(const std::wstring& a, const GraphicsStructures::Morph::NodeInfo& b)
    : first(a), second(b)
{
}
