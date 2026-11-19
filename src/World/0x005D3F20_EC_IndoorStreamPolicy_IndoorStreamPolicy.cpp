class ILayoutPolicy {
public:
    ILayoutPolicy() { baseUnk4 = 4; }
    virtual ~ILayoutPolicy() {}
    virtual void Decide() = 0;
    int baseUnk4;
};

namespace EC {
class IndoorStreamPolicy : public ILayoutPolicy {
public:
    IndoorStreamPolicy(float nearDistance, float farDistance);
    virtual ~IndoorStreamPolicy() {}
    virtual void Decide();
    float nearSq;
    float unkC;
    float unk10;
};
}

// FUNCTION: 0x005D3F20
EC::IndoorStreamPolicy::IndoorStreamPolicy(float nearDistance, float farDistance)
{
    nearSq = nearDistance * nearDistance;
    nearDistance = farDistance - 4.0;
    unkC = nearDistance * nearDistance;
    nearDistance = farDistance + 4.0;
    unk10 = nearDistance * nearDistance;
}
