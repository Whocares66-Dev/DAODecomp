// Candidate for 0x00529C00 Eclipse::IGraphicsInternal::DeferDelete. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    int pad0[0x174 / 4];
    std::vector<unsigned int> deferredDeletes;
    void DeferDelete(unsigned int obj);
};
}

// FUNCTION: 0x00529C00
void Eclipse::IGraphicsInternal::DeferDelete(unsigned int obj)
{
    deferredDeletes.push_back(obj);
}
