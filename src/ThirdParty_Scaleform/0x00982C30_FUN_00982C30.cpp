namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Unknown980BD0 { int value; int unk4; unsigned char unk8; void FUN_00980BD0(int value, unsigned char flag); };
__forceinline void* operator new(unsigned int, void* where) { return where; }
class GASValue {
public:
    unsigned char type;
    unsigned char pad[3];
    Unknown980BD0 data;
    GASValue(int* param);
};
class GASCFunctionObject { public: GASCFunctionObject(int*); };
void Unknown980BD0::FUN_00980BD0(int value, unsigned char flag) { unk8 = flag; this->value = value; unk4 = 0; }
// Creates a function object value from the supplied function.
// FUNCTION: 0x00982C30
GASValue::GASValue(int* param)
{
    type = 8;
    GASCFunctionObject* p = (GASCFunctionObject*)GMemory::Alloc(0x34);
    if (p != 0) {
        ((unsigned int*)p)[1] = 0x56471e89;
        ((unsigned int*)p)[2] = 0x9fe1234a;
        p = new (p) GASCFunctionObject(param);
    } else {
        p = 0;
    }
    data.FUN_00980BD0((int)p, 0);
}

