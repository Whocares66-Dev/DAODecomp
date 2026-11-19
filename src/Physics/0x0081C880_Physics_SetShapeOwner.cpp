void* operator_new(unsigned int size);

class Physics {
public:
    class ShapeUserRecord {
    public:
        ShapeUserRecord() throw();
        void* prototype;
        float unk4;
        bool unk8;
    };
    class Shape {
    public:
        int unk0;
        ShapeUserRecord* userRecord;
    };
    static void __cdecl SetShapeOwner(void* shape, void* prototype);
};

// FUNCTION: 0x0081C880
void __cdecl Physics::SetShapeOwner(void* shape, void* prototype)
{
    if (shape == 0) {
        return;
    }
    Physics::Shape* s = (Physics::Shape*)shape;
    if (s->userRecord == 0) {
        if (prototype == 0) {
            return;
        }
        Physics::ShapeUserRecord* rec = new Physics::ShapeUserRecord();
        rec->prototype = prototype;
        s->userRecord = rec;
    } else {
        s->userRecord->prototype = prototype;
    }
}
