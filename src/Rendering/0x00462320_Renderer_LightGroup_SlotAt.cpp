extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace std {
template<class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int pos) {
        if (!(pos < size())) { _invalid_parameter_noinfo(); }
        return *(_Myfirst + pos);
    }
};
}

extern void* DAT_00C1EF24;

static inline void*& NullSlot() { return DAT_00C1EF24; }

namespace Renderer {
class LightGroup {
public:
    void* SlotAt(unsigned int index);
    std::vector<void*> indices;
};
}

// FUNCTION: 0x00462320
void* Renderer::LightGroup::SlotAt(unsigned int index)
{
    void** p;
    if (index < indices.size())
        p = &indices[index];
    else
        p = &NullSlot();
    return *p;
}
