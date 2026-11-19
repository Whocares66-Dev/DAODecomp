// Candidate for 0x00529510 Eclipse::IGraphicsInternal::RegisterObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int unk0;
    std::vector<unsigned int> objects;
    void RegisterObject(unsigned int obj);
};
}

// FUNCTION: 0x00529510
void Eclipse::IGraphicsInternal::RegisterObject(unsigned int obj)
{
    objects.push_back(obj);
}
