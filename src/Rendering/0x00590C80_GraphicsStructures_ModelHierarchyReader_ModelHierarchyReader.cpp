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
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<>
struct vector<wstring> {
    void* first;
    void* last;
    void* end;
    int extra;
    vector(unsigned int count = 0);
    ~vector();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object = 0);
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
    ModelHierarchyReader(unsigned int arg);
    ~ModelHierarchyReader();
};
}

// FUNCTION: 0x00590C80
GraphicsStructures::ModelHierarchyReader::ModelHierarchyReader(unsigned int arg) : pad1(arg)
{
}
