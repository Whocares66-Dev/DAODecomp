namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
    void operator=(wstring& other);
};
}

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
    virtual bool GetStringByRowId(unsigned int rowId, unsigned int key, void* out);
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

class CCPlaceable {
public:
    int pad0[0x668 / 4];
    unsigned short bodyBagAppearanceType;
    void CacheBodyBagAppearanceType(void* creature);
    void GetBodyBagModelName(void* out, void* creature);
};

// FUNCTION: 0x0074CB80
void CCPlaceable::GetBodyBagModelName(void* out, void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    table->GetStringByRowId(bodyBagAppearanceType, 0xce39bfcd, out);
    std::wstring* s = (std::wstring*)out;
    if (((int*)out)[5] == 0) {
        *s = std::wstring("PLC_BonePile_01_0");
    }
}
