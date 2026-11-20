class CCObject {
public:
    int pad0[0x2b0 / 4];
    unsigned int unk2b0;
    unsigned int unk2b4;
};
class AIMaster {
public:
    int ClearAILevel(void* object);
    int SetAILevel(CCObject* object, unsigned int level);
};
class ScriptBackend {
public:
    int ForScript_SetAILevel(CCObject* object, unsigned int level);
};
// FUNCTION: 0x0064B480
int ScriptBackend::ForScript_SetAILevel(CCObject* object, unsigned int level)
{
    if (object->unk2b4 == 0) {
        if (object->unk2b0 == level) return 1;
        if (level == 0xffffffff) return reinterpret_cast<AIMaster*>(this)->ClearAILevel(object);
        if (level <= 4) return reinterpret_cast<AIMaster*>(this)->SetAILevel(object, level);
    }
    return 0;
}
