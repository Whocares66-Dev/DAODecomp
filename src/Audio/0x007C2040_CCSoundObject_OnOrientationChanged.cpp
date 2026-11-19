class SoundEventInstance {
public:
    void Set3DOrientation(void* forward);
};

class CCObject {
public:
    void OnOrientationChanged();
};

class CCSoundObject : public CCObject {
public:
    int pad0[0x130 / 4];
    int orientation[(0x440 - 0x130) / 4];  // +0x130
    SoundEventInstance* eventInstance;     // +0x440
    void OnOrientationChanged();
};

// FUNCTION: 0x007C2040
void CCSoundObject::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    if (eventInstance != 0) {
        eventInstance->Set3DOrientation(orientation);
    }
}
