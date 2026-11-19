class EffectList {
public:
    void WriteToSave(void* saveStruct);
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual EffectList* vf08();
    void WriteToSave(void* saveStruct);
};

// FUNCTION: 0x0079F200
void SEffectsHolder::WriteToSave(void* saveStruct)
{
    EffectList* list = vf08();
    if (list != 0) {
        list->WriteToSave(saveStruct);
    }
}
