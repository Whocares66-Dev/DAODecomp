class CCObject {
public:
    void OnPositionChanged(void* pos, void* arg);
};

class CCAreaOfEffectObject : public CCObject {
public:
    int pad0[0x120 / 4];
    int field_0x120[(0x254 - 0x120) / 4];  // +0x120
    int field_0x254;                       // +0x254
    void OnPositionChanged(void* pos, void* arg);
    void ScanCreatures(void* from, void* to);
};

// FUNCTION: 0x007E64A0
void CCAreaOfEffectObject::OnPositionChanged(void* pos, void* arg)
{
    CCObject::OnPositionChanged(pos, arg);
    if (field_0x254 != -1) {
        ScanCreatures(field_0x120, pos);
    }
}
