class GASSuperObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C(int);
    int pad04[7];
    GASSuperObject* unk20;
    int FUN_00939D20(int);
};

// Dispatch the virtual operation on the nested object at offset 0x10.
// FUNCTION: 0x00939D20
int GASSuperObject::FUN_00939D20(int arg) {
    return reinterpret_cast<GASSuperObject*>(reinterpret_cast<char*>(unk20) + 0x10)->vf1C(arg);
}

