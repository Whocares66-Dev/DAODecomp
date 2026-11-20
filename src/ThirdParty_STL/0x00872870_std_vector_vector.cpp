struct Guard { Guard() {} ~Guard(); };
namespace D3DDriver { struct ShaderMember { int d[7]; bool operator==(const ShaderMember& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderMember& o) const { return d[0] < o.d[0]; } }; }
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}
// FUNCTION: 0x00872870 std::vector<D3DDriver::ShaderMember>::vector
std::vector<D3DDriver::ShaderMember>::vector(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) resize(count);
}
