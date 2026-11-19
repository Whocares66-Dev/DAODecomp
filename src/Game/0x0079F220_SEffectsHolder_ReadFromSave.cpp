// Candidate for 0x0079F220 SEffectsHolder::ReadFromSave.

class EffectList {
public:
    void ReadFromSave(void* a, void* b, void* c);
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual EffectList* vf08();
    void ReadFromSave(void* a, void* b, void* c);
};

// FUNCTION: 0x0079F220
void SEffectsHolder::ReadFromSave(void* a, void* b, void* c)
{
    EffectList* list = vf08();
    if (list) {
        list->ReadFromSave(a, b, c);
    }
}
