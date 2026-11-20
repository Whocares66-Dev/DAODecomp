struct GASObjectInterface {
    virtual ~GASObjectInterface();
    struct Data {
        int unk0, unk4;
        struct VTable {
            void* unk0;
            void (__fastcall *release)(Data*, int);
        } *unk8;
    } *unk4;
};
// Resets the interface vtable and releases its associated object.
// FUNCTION: 0x0099B5E0
GASObjectInterface::~GASObjectInterface() {
    if (unk4) unk4->unk8->release(unk4, 0);
}
