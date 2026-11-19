// Candidate for 0x00753170 CCItem::GetSoundVariation.

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void GetIntByRowId(unsigned int row, unsigned int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CCItem {
public:
    virtual ~CCItem();
    int pad0[(0x464 - 4) / 4];
    unsigned short baseItem;
    int GetSoundVariation();
};

// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(6);
    if (table != 0) {
        table->GetIntByRowId(baseItem, 0xec2488dc, &result);
    }
    return result;
}
