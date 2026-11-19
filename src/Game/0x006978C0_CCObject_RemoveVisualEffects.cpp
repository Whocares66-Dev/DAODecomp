// Candidate for 0x006978C0 CCObject::RemoveVisualEffects. Check: python tools/daocheck.py <this file>

class SEffectsHolder {
public:
    void StopAllEffectVisuals();
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class VfxManager {
public:
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr4;
    int pad8[0x1a];
    SEffectsHolder effects70;
    void RemoveVisualEffects();
};

// FUNCTION: 0x006978C0
void CCObject::RemoveVisualEffects()
{
    effects70.StopAllEffectVisuals();
    unsigned int objectId = attr4.Get();
    bool stop = false;
    VfxManager::Get()->RemoveEffectsOfObject(objectId, stop);
}
