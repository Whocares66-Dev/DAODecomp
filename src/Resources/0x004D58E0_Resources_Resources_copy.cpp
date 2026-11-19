// Candidate for 0x004D58E0 Resources::Resources_copy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Resources {
public:
    void* resource;
    void Assign(void* other);
    void* Resources_copy(void* other);
};

// FUNCTION: 0x004D58E0
void* Resources::Resources_copy(void* other)
{
    resource = 0;
    Assign(other);
    return this;
}
