namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    std::vector<void*> v4;
    std::vector<void*> v14;
    std::vector<void*> v24;
    int pad2[0x30 / 4];
    std::wstring name;
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
};
}

// FUNCTION: 0x0081C080
Physics::RigidBodyPrototype::~RigidBodyPrototype()
{
    ((ECBase::ECDynArray*)&v24)->DeleteAll(false);
    ((ECBase::ECDynArray*)&v14)->DeleteAll(false);
    ((ECBase::ECDynArray*)&v4)->DeleteAll(false);
}
