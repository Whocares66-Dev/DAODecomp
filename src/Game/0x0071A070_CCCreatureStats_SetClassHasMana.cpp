class C2DASource {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void GetIntByRowId(unsigned int rowId, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    char pad0[4];
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class BoolAttribute {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetValue(bool value);
};

class CCCreatureStats {
public:
    char pad0[0x6c];
    BoolAttribute classHasMana;
    void SetClassHasMana(int param_1);
};

// FUNCTION: 0x0071A070
void CCCreatureStats::SetClassHasMana(int param_1) {
    C2DASource* table = g_rules->gdaStore->FindTable(3);
    if (table != 0) {
        unsigned int local = 0;
        table->GetIntByRowId(param_1, 0x34e302cf, (int*)&local);
        classHasMana.SetValue(local != 0);
    }
}
