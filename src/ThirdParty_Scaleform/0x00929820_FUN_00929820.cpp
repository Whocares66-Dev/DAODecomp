class GMemory { public: static void __stdcall Free(void*); };
struct Data { int refs; char flag; };
struct Object;
struct ObjectVTable { void (__fastcall *first)(Object*); void (__fastcall *second)(Object*, int); };
struct Object { int unk0, unk4; ObjectVTable* table; };
class GASTextFieldObject {
public:
    char pad0[0x30];
    Data* unk30;
    Object* unk34;
    int FUN_00929820();
};
// Clears unused data and invokes the object's callbacks.
// FUNCTION: 0x00929820
int GASTextFieldObject::FUN_00929820() {
    if (unk34 && !unk30->flag) {
        Data* data = unk30;
        if (data && --data->refs == 0) GMemory::Free(data);
        unk30 = 0;
        unk34 = 0;
    }
    Object* p = unk34;
    if (p) {
        p->table->first(p);
        p->table->first(p);
        p->table->second(p, 0);
        p->table->second(p, 0);
    }
    return (int)p;
}

