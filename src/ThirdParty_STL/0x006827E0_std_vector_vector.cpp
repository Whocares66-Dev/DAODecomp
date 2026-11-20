struct Guard { Guard() {} ~Guard(); };
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n, T value);
    int pad0; T* first; T* last; T* end; Guard guard;
};
}
struct unk_12byte { int d[3]; };
// FUNCTION: 0x006827E0 std::vector<unk_12byte>::vector
std::vector<unk_12byte>::vector(unsigned int n) : first(0), last(0), end(0) {
    if (n > 0) resize(n, unk_12byte());
}
