namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(int unused);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    std::vector<void*> list;
    unsigned int strongCount;
    Mutex mutex;
    SynchSafePointerListBase();
};
}

// FUNCTION: 0x004FA3D0
Multithreading::SynchSafePointerListBase::SynchSafePointerListBase()
    : list(0), mutex(true, 0)
{
}
