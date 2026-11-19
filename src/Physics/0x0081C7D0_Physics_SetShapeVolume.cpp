namespace Physics {
class ShapeUserRecord {
public:
    ShapeUserRecord() throw();
    int unk0;
    float volume;
    int unk8;
};

class ShapeHolder {
public:
    int unk0;
    ShapeUserRecord* userRecord;
};

class Physics {
public:
    static void __cdecl SetShapeVolume(void* shape, float volume);
};
}

// FUNCTION: 0x0081C7D0
void __cdecl Physics::Physics::SetShapeVolume(void* shape, float volume)
{
    ::Physics::ShapeHolder* holder = (::Physics::ShapeHolder*)shape;
    if (holder) {
        if (holder->userRecord == 0) {
            if (volume != 10.0f) {
                ::Physics::ShapeUserRecord* rec = new ::Physics::ShapeUserRecord();
                rec->volume = volume;
                holder->userRecord = rec;
            }
        } else {
            holder->userRecord->volume = volume;
        }
    }
}
