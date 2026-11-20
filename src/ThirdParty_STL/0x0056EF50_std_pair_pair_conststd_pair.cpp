namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[6];
    vector(const vector& other);
    ~vector();
};
}
namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad[10];
    hash_map(const hash_map& other);
    ~hash_map();
};
}
namespace Math { struct Vector4f { float x, y, z, w; }; }
struct StringMap {
    stdext::hash_map<std::wstring, std::vector<Math::Vector4f> > map;
    std::wstring name;
    std::vector<Math::Vector4f> defaultValue;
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
// FUNCTION: 0x0056EF50
std::pair<std::wstring, StringMap>::pair(const std::pair<std::wstring, StringMap>& other)
    : first(other.first), second(other.second)
{
}
