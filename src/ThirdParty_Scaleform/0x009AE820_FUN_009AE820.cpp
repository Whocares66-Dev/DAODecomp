struct Obj {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(unsigned*);
    int pad[4]; Obj** unk14;
    bool FUN_009AE730();
    void Copy(unsigned*);
    bool FUN_009AE820(unsigned*);
};
// Copies through the virtual operation or the referenced object when available.
// FUNCTION: 0x009AE820
bool Obj::FUN_009AE820(unsigned* out) {
    if (FUN_009AE730()) { v60(out); return true; }
    if (*unk14) { (*unk14)->Copy(out); return true; }
    return false;
}
