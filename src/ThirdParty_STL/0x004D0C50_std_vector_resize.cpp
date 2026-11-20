struct Resource {
    Resource();
    Resource(const Resource& other);
    ~Resource();
    int pad[16];
};
namespace std {
template<class T> struct vector { void resize(unsigned int n); void resize(unsigned int n, T v); };
}
// FUNCTION: 0x004D0C50 std::vector<Resource>::resize
void std::vector<Resource>::resize(unsigned int n) { resize(n, Resource()); }
