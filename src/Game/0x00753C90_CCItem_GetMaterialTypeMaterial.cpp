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
    virtual void GetIntByRowId(int rowId);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace SmartData {
class IntAttribute {
public:
    int Get(unsigned int columnHash, int* out);
};
}

class CCItem {
public:
    int pad0[0x4FC / 4];
    SmartData::IntAttribute materialType;
    int GetMaterialTypeMaterial();
};

// FUNCTION: 0x00753C90
int CCItem::GetMaterialTypeMaterial()
{
    SmartData::IntAttribute* a = &materialType;
    int local_4 = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0) {
        table->GetIntByRowId(a->Get(0x56bce3d9, &local_4));
    }
    return local_4;
}
