#pragma once
namespace std {
template<class T> struct vector {
    int pad[4];
    vector(int);
    void push_back(const T&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad[4];
    void RemoveAt(unsigned int);
};
}
namespace Multithreading {
class Mutex {
public:
    Mutex(bool, int);
    ~Mutex();
    int pad[4];
};
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    void RemoveHolder(unsigned int, bool);
    void AddHolder(unsigned int, bool);
    void AddHolder(unsigned int, bool) const;
    unsigned int ReleaseStrong();
    unsigned int AcquireStrong();
    SynchSafePointerListBase();
    void Remove(unsigned int, bool);
    mutable std::vector<void*> list;
    mutable unsigned int strongCount;
    mutable Mutex mutex;
};
}
