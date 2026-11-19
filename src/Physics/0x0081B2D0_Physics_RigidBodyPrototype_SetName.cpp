// Candidate for 0x0081B2D0 Physics::RigidBodyPrototype::SetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

namespace Physics {
class RigidBodyPrototype {
public:
    int pad0[0x64 / 4];
    std::wstring name;
    void SetName(const std::wstring& n);
};
}

// FUNCTION: 0x0081B2D0
void Physics::RigidBodyPrototype::SetName(const std::wstring& n)
{
    name = n;
}
