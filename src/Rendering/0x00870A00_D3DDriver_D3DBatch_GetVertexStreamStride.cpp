extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template <class T> class ECDynArray {
public:
    T* m_first;
    T* m_last;
    T* m_end;
    static T s_default;
    __forceinline unsigned size() const { return m_first == 0 ? 0 : (unsigned)(m_last - m_first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(m_first + i); }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
class D3DDriver { public: class D3DBatch { public:
    char pad0[0x50];
    int unk50;
    ECBase::ECDynArray<int> streamStrides;
    unsigned GetVertexStreamStride(unsigned index);
}; };
// FUNCTION: 0x00870A00
unsigned D3DDriver::D3DBatch::GetVertexStreamStride(unsigned index) { return streamStrides[index]; }
