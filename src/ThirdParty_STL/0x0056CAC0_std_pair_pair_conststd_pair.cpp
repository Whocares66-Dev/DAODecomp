namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[2];
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
};
}

struct StringMap {
    int pad[2];
    StringMap(const StringMap& other);
    ~StringMap();
};

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& other);
    ~pair();
};
}

// FUNCTION: 0x0056CAC0 std::pair<Multithreading::SynchSafePointer<int>,StringMap>::pair
std::pair<Multithreading::SynchSafePointer<int>, StringMap>::pair(const std::pair<Multithreading::SynchSafePointer<int>, StringMap>& other)
    : first(other.first), second(other.second)
{
}
template struct std::pair<Multithreading::SynchSafePointer<int>, StringMap>;
