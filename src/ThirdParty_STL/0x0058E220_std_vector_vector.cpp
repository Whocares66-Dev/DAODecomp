namespace GraphicsStructures { struct TriangleIndices16 { unsigned short a, b, c; }; }
struct Alloc { int unk0; };
struct Guard { Guard() {} ~Guard(); };
namespace std {
template<class T> class vector : public Alloc {
public:
 vector(unsigned int n);
 void resize(unsigned int n, T value);
 T* first; T* last; T* _Myend;
 Guard guard;
};
template<class T> vector<T>::vector(unsigned int n) : first(0), last(0), _Myend(0) {
 if (n > 0) { T value = T(); resize(n, value); }
}
}
// FUNCTION: 0x0058E220 std::vector<GraphicsStructures::TriangleIndices16>::vector
template class std::vector<GraphicsStructures::TriangleIndices16>;
