struct FeslUnknown_0041FE20 {
    int pad0[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, unsigned);
    void FUN_00424690(const char*, const char*);
};

struct FeslAttrSource {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void v22(FeslUnknown_0041FE20*, const char*, const char*);
};

struct FeslUnknown_00428E90 {
    void FUN_00428E90(FeslUnknown_0041FE20*, int);
    void FUN_00428F80(FeslUnknown_0041FE20*, unsigned, unsigned, const char*, FeslAttrSource*, int, const char*);
};

extern const char DAT_00ADFF52[];

// Builds a MAGU request with LID, GID, NAME, optional B-U- attributes, JOIN status, and optional RT.
// FUNCTION: 0x00428F80
void FeslUnknown_00428E90::FUN_00428F80(FeslUnknown_0041FE20* cfg, unsigned lid, unsigned gid, const char* name, FeslAttrSource* attr, int status, const char* rt)
{
    cfg->FUN_0041FE20();
    cfg->unk18 = 0x5547414d;
    cfg->unk28 = 3;
    cfg->FUN_00424580("LID", lid);
    cfg->FUN_00424580("GID", gid);
    cfg->FUN_00424690("NAME", name);
    if (attr) {
        attr->v22(cfg, "B-U-", DAT_00ADFF52);
    }
    FUN_00428E90(cfg, status);
    if (rt) {
        cfg->FUN_00424690("RT", rt);
    }
}
