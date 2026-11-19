class CCObject {
public:
    void SetActive(bool active);
};

// keeps its own CCPlaceable: C2352 'CCObject::SetActive' : illegal call of non-static member function
class CCPlaceable : public CCObject {
public:
    int pad0[0x658 / 4];
    unsigned short state;
    void ApplyWalkPatch(unsigned short s, bool flag);
    void SetActive(bool active);
};

// FUNCTION: 0x0074F200
void CCPlaceable::SetActive(bool active)
{
    CCObject::SetActive(active);
    if (active) {
        ApplyWalkPatch(state, false);
        return;
    }
    ApplyWalkPatch(state, true);
}
