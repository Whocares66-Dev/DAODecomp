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
    virtual void GetFloatByRowId(unsigned short row, unsigned int column, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CCPlaceable {
public:
    int pad0[0x668 / 4];
    unsigned short bodyBagAppearanceType;
    void CacheBodyBagAppearanceType(void* creature);
    float GetBodyBagPersonalSpace(void* creature);
};

// FUNCTION: 0x0074CC30
float CCPlaceable::GetBodyBagPersonalSpace(void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    float out = 0.0f;
    table->GetFloatByRowId(bodyBagAppearanceType, 0xb04db298, &out);
    return out;
}
