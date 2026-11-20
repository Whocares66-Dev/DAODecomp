struct Guard { Guard() {} ~Guard(); };
struct ScriptVariable { int d[5]; ScriptVariable() { d[0] = 0; } };
namespace std {
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* end; Guard guard;
    vector(unsigned int n);
    void resize(unsigned int n, T val);
};
template<class T> vector<T>::vector(unsigned int n) : first(0), last(0), end(0) { if (n > 0) resize(n, T()); }
}
// FUNCTION: 0x00703960 std::vector<ScriptVariable>::vector
template std::vector<ScriptVariable>::vector(unsigned int);
