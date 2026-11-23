#pragma once

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {

#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
#if defined(vector) || defined(std)
template<class T> struct vector {
    int pad[4];
    vector(int);
    void push_back(const T&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
#else
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    vector(int);
    unsigned size();
    bool empty();
    __forceinline unsigned Count() const { if (!first) return 0; return static_cast<unsigned>(last-first); }
    __forceinline unsigned Add(T value) { reinterpret_cast<vector<unsigned>*>(this)->push_back(reinterpret_cast<unsigned>(value)); return Count()-1; }
    __forceinline T& operator[](unsigned i) { if (!(i < Count())) _invalid_parameter_noinfo(); return first[i]; }
    static T s_default;
    __declspec(noalias) void push_back(const T&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
#endif
#endif

}
namespace ECBase {

#if !defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
#if defined(vector) || defined(std) || defined(ECDynArray) || defined(ECBase) || defined(Multithreading)
template<class T> class ECDynArray {
public:
    int pad[4];
    void RemoveAt(unsigned int);
};
#else
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int);
    T* At(unsigned); T* Back(); void DeleteAll(bool);
};
#endif
#endif

}
namespace Multithreading {
#if !defined(DAO_DECL_MUTEX) || defined(Mutex)
#if !defined(Mutex)
#define DAO_DECL_MUTEX
#endif
class Mutex { public: Mutex(bool, int); ~Mutex();
#if defined(Multithreading) || defined(Mutex)
    int pad[4];
#else
    int pad[8];
#endif
 };
#endif





#if !defined(DAO_DECL_SYNCHSAFEPOINTERLISTBASE) || defined(SynchSafePointerListBase) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointerListBase) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTERLISTBASE
#endif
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
#endif

}
