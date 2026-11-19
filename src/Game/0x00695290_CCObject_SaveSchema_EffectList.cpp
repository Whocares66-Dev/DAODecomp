class EffectsHolder {
public:
    int AddEffectListField(int);
};

class CCObject {
public:
    int SaveSchema_EffectList(int a0);
};
// FUNCTION: 0x00695290
int CCObject::SaveSchema_EffectList(int a0)
{
    return ((EffectsHolder*)this)->AddEffectListField(a0);
}
