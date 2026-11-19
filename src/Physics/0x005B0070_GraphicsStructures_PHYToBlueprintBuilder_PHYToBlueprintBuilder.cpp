// Candidate for 0x005B0070 GraphicsStructures::PHYToBlueprintBuilder::~PHYToBlueprintBuilder.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    T* first;
    T* last;
    T* end;
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer() { Release(); }
    void Release();
private:
    void* ptr;
};
}

namespace GraphicsStructures {
class PHYBuilder {
public:
    virtual ~PHYBuilder() {}
};

class PHYToBlueprintBuilder : public PHYBuilder {
public:
    virtual ~PHYToBlueprintBuilder();
private:
    Multithreading::SynchSafePointer data4;
    int pad8;
    std::vector<void*> list0C;
};
}

// FUNCTION: 0x005B0070
GraphicsStructures::PHYToBlueprintBuilder::~PHYToBlueprintBuilder()
{
}
