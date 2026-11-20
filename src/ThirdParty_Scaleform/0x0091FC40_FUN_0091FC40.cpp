struct GFxCharacter {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void ReturnFalse_4(void*);
    virtual void FUN_0091FC40(void*, void*);
};

// Forwards the first argument to virtual slot 27.
// FUNCTION: 0x0091FC40
void GFxCharacter::FUN_0091FC40(void* arg, void* unused)
{
    ReturnFalse_4(arg);
}
