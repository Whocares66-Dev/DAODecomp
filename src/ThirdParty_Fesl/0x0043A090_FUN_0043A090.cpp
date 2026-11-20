// Looks up an entry by name (+4), then a sub-entry by name (+0x24), and returns its flag at +0x74.
struct FeslEntry {
    char pad[0x74];
    bool flag74;
};
struct FeslGroup {
    FeslEntry* FUN_00439AD0(const char* name);
};
struct FeslRegistry {
    FeslGroup* FUN_00439C00(const char* name);
};
struct FeslProvider {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual FeslRegistry* GetRegistry();
};
extern FeslProvider* DAT_00C1D9E4;

struct FeslKey {
    char pad0[4];
    char name1[0x20];
    char name2[0x20];
    bool FUN_0043A090();
};

// FUNCTION: 0x0043A090
bool FeslKey::FUN_0043A090()
{
    FeslRegistry* r = DAT_00C1D9E4->GetRegistry();
    FeslGroup* g = r->FUN_00439C00(name1);
    if (g) {
        FeslEntry* e = g->FUN_00439AD0(name2);
        if (e)
            return e->flag74;
    }
    return false;
}
