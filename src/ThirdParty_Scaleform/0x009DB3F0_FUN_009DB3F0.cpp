struct GFxObject
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    int unk04[8];
    int unk24;
};
struct Entry
{
    int unk00;
    GFxObject *unk04;
};
struct Values
{
    Entry *unk00;
    unsigned unk04;
    void FUN_0096A4B0(int);
    void FUN_009DB3F0();
};
// Releases each object and clears its link, then resets the array.
// FUNCTION: 0x009DB3F0
void Values::FUN_009DB3F0()
{
    unsigned count = unk04;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *entry = &unk00[i];
        GFxObject *object = entry->unk04;
        if (object)
            object->v74();
        entry->unk04->unk24 = 0;
    }
    FUN_0096A4B0(0);
}
