struct Data { int pad[0x1d8/4]; int unk1D8; int unk1DC; };
struct Input { int pad[0x78/4]; Data* unk78; };
struct Interface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(Data**, int*, void*);
};
struct Output { int pad[4]; Interface iface; };
// Invokes the interface twice with adjacent fields and buffers.
// FUNCTION: 0x009C66E0
void FUN_009C66E0(Input* input, Output* output, char* buffer) {
    Data** data = &input->unk78;
    Interface* iface = &output->iface;
    iface->f34(data, &(*data)->unk1D8, buffer);
    iface->f34(data, &(*data)->unk1DC, buffer + 0x10);
}
