namespace std {
class wstring {
public:
    ~wstring();
};
template<class T>
struct vector {
    void* first;
    void* last;
    void* end;
    int extra;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<>
struct vector<wstring> {
    void* first;
    void* last;
    void* end;
    int extra;
    ~vector();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    std::vector<std::wstring> names;
    std::vector<void*> ptrs;
    int pad1;
    Multithreading::SynchSafePointer sync;
    ~ModelHierarchyReader();
};
}

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}
