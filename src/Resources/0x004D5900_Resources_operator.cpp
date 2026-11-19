// Candidate for 0x004D5900 Resources::operator=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Resources {
public:
    void Assign(void* other);
    Resources& operator=(const Resources& other);
};

// FUNCTION: 0x004D5900
Resources& Resources::operator=(const Resources& other)
{
    Assign(const_cast<Resources*>(&other));
    return *this;
}
