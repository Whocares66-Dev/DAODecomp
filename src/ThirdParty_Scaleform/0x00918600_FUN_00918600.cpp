struct C { int pad0[11]; float values[4]; };
struct B { int pad0[7]; C* value; };
struct A { int pad0[4]; B* next; };
struct GFxMovieDefImpl { int pad0[7]; A* field_0x1C; float* vfunction10(float* out); };
float FUN_00915B20(float value);

// FUNCTION: 0x00918600
float* GFxMovieDefImpl::vfunction10(float* out)
{
    A* a = field_0x1C;
    B* b = a->next;
    float* values = b->value->values;
    out[0] = FUN_00915B20(values[0]);
    out[1] = FUN_00915B20(values[1]);
    out[2] = FUN_00915B20(values[2]);
    out[3] = FUN_00915B20(values[3]);
    return out;
}
