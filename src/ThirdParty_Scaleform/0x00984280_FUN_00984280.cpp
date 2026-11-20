struct Source {
    virtual void vf00();
    virtual void vf04();
    virtual unsigned vf08();
};
struct Target {
    void FUN_00983EA0(Source*);
    void FUN_00984200(Source*);
    void FUN_00984280(Source*);
};
// Dispatches a source to one of two handlers based on its type.
// FUNCTION: 0x00984280
void Target::FUN_00984280(Source* source) {
    switch (source->vf08()) { case 2: case 3: case 4: case 5:
        FUN_00983EA0((Source*)((char*)source - 0x6c));
        break;
    default:
        FUN_00984200((Source*)((char*)source - 0x10));
    }
}

