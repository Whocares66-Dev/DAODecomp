// Candidate for 0x00451950 Vector3::Vector3. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Vector3 {
public:
    float x;
    float y;
    float z;
    Vector3();
};

// FUNCTION: 0x00451950
Vector3::Vector3()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}
