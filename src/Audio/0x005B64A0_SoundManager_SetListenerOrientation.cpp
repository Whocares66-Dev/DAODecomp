// Candidate for 0x005B64A0 SoundManager::SetListenerOrientation. Check: python tools/daocheck.py <this file>

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void SetListenerOrientation(void* forward, void* up);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void SetListenerOrientation(void* forward, void* up);
};

// FUNCTION: 0x005B64A0
void SoundManager::SetListenerOrientation(void* forward, void* up)
{
    if (renderer) {
        renderer->SetListenerOrientation(forward, up);
    }
}
