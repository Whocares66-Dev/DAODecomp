// Candidate for 0x0079C390 CreatureProperty::SetLimitsFromRow.

class RowTable {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void GetRowValue(unsigned int row, unsigned int key, float *out);
};

class CreatureProperty {
public:
    int pad0[11];   // +0x00..+0x2B
    float minimum;  // +0x2C
    int unk30;      // +0x30
    float maximum;  // +0x34

    void SetLimits(float maximum, float minimum);
    void SetLimitsFromRow(void *table, unsigned int row);
};

// FUNCTION: 0x0079C390
void CreatureProperty::SetLimitsFromRow(void *table, unsigned int row)
{
    RowTable *t = (RowTable *)table;
    float maximum;
    float minimum;
    t->GetRowValue(row, 0x61d4debf, &maximum);
    t->GetRowValue(row, 0xb8f84387, &minimum);
    SetLimits(maximum, minimum);
}
