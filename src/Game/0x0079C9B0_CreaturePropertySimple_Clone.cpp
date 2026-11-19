void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* where) { return where; }

class CreaturePropertySimple {
public:
    CreaturePropertySimple(const CreaturePropertySimple* source, void* stats);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void* Clone(void* stats);
    virtual float GetTotal();
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void* structReaderOrWriter);
    virtual void ReadFromSave(void* structReaderOrWriter);
    virtual void ClearModified();
    int pad0[4];
    float base;
    float baseAsCleared;
};

// FUNCTION: 0x0079C9B0
void* CreaturePropertySimple::Clone(void* stats)
{
    void* p = operator_new(0x54);
    if (p != 0) {
        return new (p) CreaturePropertySimple(this, stats);
    }
    return 0;
}
