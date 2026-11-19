// Candidate for 0x0079C330 CreatureProperty::CreatureProperty.

extern "C" wchar_t * __cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);

class CreatureProperty {
public:
    CreatureProperty(void *source);
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void * Clone(void*owner) = 0;
    virtual float GetTotal() = 0;
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual float GetModifier();
    virtual void AddModifier(float value);
    virtual void SetModifier(float value);
    virtual float GetCurrent();
    virtual void AddCurrent(float value);
    virtual void SetCurrent(float value);
    virtual void SetMinimumCurrent(float value);
    virtual void Regenerate();
    virtual void SetRegenerationParameter(int kind, int value);
    virtual int GetSaveStructType() = 0;
    virtual bool IsModified();
    virtual void WriteToSave(void*structReaderOrWriter);
    virtual void ReadFromSave(void*structReaderOrWriter);
    virtual void ClearModified();

    wchar_t name[20];
    float minimum;
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
};

// FUNCTION: 0x0079C330
CreatureProperty::CreatureProperty(void *source)
{
    char *src = (char *)source;
    minimum = *(float *)(src + 0x2c);
    minimumAsCleared = *(float *)(src + 0x30);
    maximum = *(float *)(src + 0x34);
    maximumAsCleared = *(float *)(src + 0x38);
    wcsncpy(name, (wchar_t *)(src + 4), 0x14);
}
