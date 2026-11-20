
// best attempt, score 12 (0 = match), Claude Sonnet (subscription): best score 12 (best.cpp): everything matches except the load of the callee's out-param: original does 'mov esi,[esp+8]; test esi,esi; mov edx,[esi]; mov ecx,esi' while mine does 'mov ecx,[esp+8]; test ecx,ecx; mov esi,ecx; mov edx,[ecx]' (3 spots, 12 bytes). Shape that gets there: callee 0x009AE9F0 as Context::GetItem(Item** out) __thiscall void, local tmp, Item* n=tmp, bool r with if(n&&GetType()==4&&Check()&&n==other) r=true; else r=false; then release if(n). Tried: direct &n (reloads, 102), smart-ptr struct with dtor (adds EH, 188), forceinline helper (57), returning Item** and *ret (82; esi loaded from [eax]), early-return forms (73-108).
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36();
    virtual int GetType();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79();
    virtual bool Check();
    int unk4;
    ItemOps* unk8;
};
struct Context { void FUN_009AE9F0(Item**); };
struct Owner {
    char pad0[0x14];
    Context** unk14;
    bool FUN_009AEA70(Item* other);
};

// Tests whether the retrieved item matches the argument, then releases it.
// FUNCTION: 0x009AEA70
bool Owner::FUN_009AEA70(Item* other) {
    if (*unk14 != 0) {
        Item* tmp;
        (*unk14)->FUN_009AE9F0(&tmp);
        Item* n = *(Item* volatile*)&tmp;
        bool r;
        if (n && n->GetType() == 4 && n->Check() && n == other) r = true;
        else r = false;
        if (n) n->unk8->second(n, 0);
        return r;
    }
    return false;
}

