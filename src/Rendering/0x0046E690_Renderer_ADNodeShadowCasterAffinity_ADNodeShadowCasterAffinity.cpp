namespace Renderer {

class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual void Matches() = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual void GetKind();
};

class ADNodeShadowCasterAffinity : public IAffinityDirective {
public:
    ADNodeShadowCasterAffinity(int partition);
    virtual void Matches();
    virtual void vf08();
    virtual void Merge();
    virtual void GetKind();
    unsigned unk4;
};

}

namespace Renderer {
namespace ShadowMaps {
unsigned int __cdecl GetPartitionMask(int index);
}
}

// FUNCTION: 0x0046E690
Renderer::ADNodeShadowCasterAffinity::ADNodeShadowCasterAffinity(int partition) {
    unk4 = Renderer::ShadowMaps::GetPartitionMask(partition);
}
