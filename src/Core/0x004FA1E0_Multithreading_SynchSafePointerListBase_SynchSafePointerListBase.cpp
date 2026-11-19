namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class Mutex {
public:
    ~Mutex();
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    std::vector<void*> list;
    unsigned int strongCount;
    Mutex mutex;
};
}

// FUNCTION: 0x004FA1E0
Multithreading::SynchSafePointerListBase::~SynchSafePointerListBase()
{
}
