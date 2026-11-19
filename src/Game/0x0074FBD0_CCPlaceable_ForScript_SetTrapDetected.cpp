class CCObject {
public:
    static void UpdateGlow();
};

class CCPlaceable {
public:
    int pad0[0x5EC / 4];
    int trapDetected;
    void StampTrapPatch();
    void UnstampTrapPatch();
    void ForScript_SetTrapDetected(int value, bool flag);
};

// FUNCTION: 0x0074FBD0
void CCPlaceable::ForScript_SetTrapDetected(int value, bool flag)
{
    if (flag || trapDetected != value) {
        trapDetected = value;
        CCObject::UpdateGlow();
        if (value != 0) {
            StampTrapPatch();
            return;
        }
        UnstampTrapPatch();
    }
}
