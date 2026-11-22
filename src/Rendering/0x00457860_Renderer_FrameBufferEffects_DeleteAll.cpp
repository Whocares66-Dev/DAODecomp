extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T& At(unsigned i) { if (i < size()) return (*this)[i]; return std::vector<T>::s_default; }
    void Clear(bool freeMemory);
};
}
namespace Renderer {
class FrameBufferEffect { public: virtual ~FrameBufferEffect(); };
class FrameBufferEffects : public ECBase::ECDynArray<FrameBufferEffect*> {
public:
    unsigned char enabled;
    void DeleteAll();
};
}
// FUNCTION: 0x00457860
void Renderer::FrameBufferEffects::DeleteAll()
{
    unsigned count = size();
    if (count != 0) {
        do {
            delete At(count - 1);
            --count;
        } while (count > 0);
    }
    ((ECBase::ECDynArray<unsigned int>*)this)->Clear(false);
}
