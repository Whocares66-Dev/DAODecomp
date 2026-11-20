// Candidate for 0x00871BE0 std::_Destroy_range<D3DDriver::ShaderConstant,std::allocator<D3DDriver::ShaderConstant>>.
#include <memory>
#include <new>

namespace D3DDriver {
// The element's string member: VC8 std::string's layout without iterator debugging (buffer or pointer at +0,
// size at +0x10, capacity at +0x14, 24 bytes). Its destructor (_Tidy(true)) is written in the element's destructor.
struct ShaderName {
    union { char buf[16]; char* ptr; } bx;
    unsigned size;
    unsigned res;
};

struct ShaderConstant {
    int unk0;
    ShaderName name;    // at +4
    int unk1C[4];       // +0x1c .. +0x2c
    ~ShaderConstant() {
        if (name.res >= 16)
            operator delete(name.bx.ptr);
        name.res = 15;
        name.size = 0;
        name.bx.buf[0] = 0;
    }
};
}

// FUNCTION: 0x00871BE0 std::_Destroy_range<D3DDriver::ShaderConstant,std::allocator<D3DDriver::ShaderConstant>>
template void std::_Destroy_range(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::allocator<D3DDriver::ShaderConstant>&, std::_Nonscalar_ptr_iterator_tag);
