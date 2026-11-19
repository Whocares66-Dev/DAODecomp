void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

extern float DAT_00AE72F8;

namespace Physics {
class ShapeUserRecord {
public:
    ShapeUserRecord();
    int unk0;
    float unk4;
    unsigned char allow8;
};
class Shape {
public:
    int pad0;
    ShapeUserRecord* userRecord;
};
void __cdecl SetShapeAllowEmitterSpawn(Shape* shape, unsigned char allow);
}

// callee body (0x0081C750), kept out of line
__declspec(noinline) Physics::ShapeUserRecord::ShapeUserRecord()
{
    unk4 = DAT_00AE72F8;
    unk0 = 0;
    allow8 = 1;
}

// FUNCTION: 0x0081C830
void __cdecl Physics::SetShapeAllowEmitterSpawn(Shape* shape, unsigned char allow)
{
    if (shape) {
        if (shape->userRecord == 0) {
            if (allow != 1) {
                ShapeUserRecord* r = (ShapeUserRecord*)operator_new(0xc);
                ShapeUserRecord* p = r ? (new (r) ShapeUserRecord()) : 0;
                p->allow8 = allow;
                shape->userRecord = p;
            }
        } else {
            shape->userRecord->allow8 = allow;
        }
    }
}
