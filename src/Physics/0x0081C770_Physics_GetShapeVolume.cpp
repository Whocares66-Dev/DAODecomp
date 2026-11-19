namespace Physics {
class ShapeData {
public:
    int unk0;
    float volume;
};

class Shape {
public:
    int unk0;
    ShapeData* data;
};

// FUNCTION: 0x0081C770
float __cdecl GetShapeVolume(Shape* shape)
{
    if (shape && shape->data) {
        return shape->data->volume;
    }
    return 10.0f;
}
}
