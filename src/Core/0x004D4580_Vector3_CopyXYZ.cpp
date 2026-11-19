// Candidate for 0x004D4580 Vector3::CopyXYZ. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Vector3 {
public:
    float x;
    float y;
    float z;
    void* CopyXYZ(void* src);
};

// FUNCTION: 0x004D4580
void* Vector3::CopyXYZ(void* src)
{
    x = *(float*)src;
    y = *(float*)((char*)src + 4);
    z = *(float*)((char*)src + 8);
    return this;
}
