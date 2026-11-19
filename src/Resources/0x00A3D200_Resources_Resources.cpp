// Candidate for 0x00A3D200 Resources::Resources. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    void* ClearDword_0x0();
};

class Resources {
public:
    Resources();
    void* resource;
};

// FUNCTION: 0x00A3D200
Resources::Resources()
{
    reinterpret_cast<Stub*>(this)->ClearDword_0x0();
}
