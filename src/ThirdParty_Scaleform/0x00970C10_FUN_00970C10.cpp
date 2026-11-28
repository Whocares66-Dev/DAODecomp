class GFxButtonCharacter
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(int);
    char pad04[0x8a];
    char unk8E;
    char pad8F[0x11];
    GFxButtonCharacter **unkA0;
    unsigned unkA4;
    void FUN_00970C10(int);
};
// Stores a flag and forwards it to each non-null child.
// FUNCTION: 0x00970C10
void GFxButtonCharacter::FUN_00970C10(int value)
{
    unsigned count = unkA4;
    unk8E = (char)value;
    for (unsigned i = 0; i < count; ++i)
    {
        GFxButtonCharacter *child = unkA0[i];
        if (child)
            child->v39(value);
    }
}
