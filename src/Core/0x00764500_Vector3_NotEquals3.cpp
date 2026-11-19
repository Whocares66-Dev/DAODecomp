class Vector3 {
public:
    float x;
    float y;
    float z;
    bool NotEquals3(void* other);
};

// FUNCTION: 0x00764500
bool Vector3::NotEquals3(void* other)
{
    Vector3* o = (Vector3*)other;
    int eq;
    if (x == o->x && y == o->y && z == o->z)
        eq = 1;
    else
        eq = 0;
    return !(unsigned char)eq;
}
