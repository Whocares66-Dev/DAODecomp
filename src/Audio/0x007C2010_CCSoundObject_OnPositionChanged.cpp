class SoundEventInstance {
public:
    void Set3DPosition(void* position);
};

class CCObject {
public:
    void OnPositionChanged(int a1, int a2);
};

class CCSoundObject : public CCObject {
public:
    int pad0[0x120 / 4];
    int field_0x120[(0x440 - 0x120) / 4];  // +0x120
    SoundEventInstance* eventInstance;     // +0x440
    void OnPositionChanged(void* position, int flag);
};

// FUNCTION: 0x007C2010
void CCSoundObject::OnPositionChanged(void* position, int flag)
{
    CCObject::OnPositionChanged((int)position, flag);
    if (eventInstance != 0) {
        eventInstance->Set3DPosition(field_0x120);
    }
}
