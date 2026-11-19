void operator delete(void*);

namespace Physics {
// FUNCTION: 0x0081C940
void DestroyShapeUserRecord(void* shape)
{
    int** rec = (int**)((char*)shape + 4);
    if (shape != 0 && *rec != 0 && **rec != 0) {
        operator delete(*rec);
        *rec = 0;
    }
}
}
