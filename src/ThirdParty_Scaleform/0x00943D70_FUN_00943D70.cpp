struct Data {
    int unk00, unk04, unk08, unk0C, unk10;
    int pad14;
    volatile float unk18, unk1C;
    float unk20;
    unsigned short unk24;
    Data* Init();
};
struct GArrayDataBase {
    Data** data;
    unsigned int size;
    void Resize(unsigned int newSize);
    Data* FUN_00943D70();
};
void* __stdcall GMemory_Alloc(unsigned int size);
Data* Data::Init() { return this; }
// Allocates and initializes an object, then appends it to the array.
// FUNCTION: 0x00943D70
Data* GArrayDataBase::FUN_00943D70() {
    Data* p=(Data*)GMemory_Alloc(0x28); if (p) { p=p->Init(); if (p) { unsigned n=size+1; Resize(n); data[n-1]=p; } } else { p=(Data*)0; } return p;
}

