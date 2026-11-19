class CCObject {
public:
    void SetVisibilityTarget(unsigned char visible);
    void SetVisibilityImmediate(unsigned char visible);
};

// keeps its own CCPlaceable: C3861 'SetVisibilityImmediate': identifier not found
class CCPlaceable : public CCObject {
public:
    int pad0[0x600 / 4];
    int isBodyBag;
    void SetIsBodyBag(int flag);
};

// FUNCTION: 0x0074BD70
void CCPlaceable::SetIsBodyBag(int flag)
{
    if (flag != 0) {
        SetVisibilityTarget(0);
        SetVisibilityImmediate(0);
    } else {
        SetVisibilityTarget(1);
        SetVisibilityImmediate(1);
    }
    isBodyBag = flag;
}
