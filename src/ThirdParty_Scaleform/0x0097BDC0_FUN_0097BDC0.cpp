class GFxASCharacter {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual char* v54();
    bool FUN_0097BDC0(int a, int b, int c, int d);
};

// Calls the associated object's operation while holding a reference.
// FUNCTION: 0x0097BDC0
bool GFxASCharacter::FUN_0097BDC0(int a, int b, int c, int d)
{
    char* base = (char*)this - 0x6c;
    char* object = ((GFxASCharacter*)base)->v54();
    if (object) {
    void** refvt = *(void***)(object + 8);
    ((void (__thiscall*)(void*))refvt[0])(object);
    void** opvt = *(void***)(object + 0x10);
    bool result = ((bool (__thiscall*)(void*, int, int, int, int))opvt[0x15])(object + 0x10, a, b, c, d);
    refvt = *(void***)(object + 8);
    ((void (__fastcall*)(void*, int))refvt[1])(object, 0);
    return result;
    }
    return false;
}
