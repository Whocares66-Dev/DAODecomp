// Candidate for 0x00872C70 std::_Copy_opt<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::_Nonscalar_ptr_iterator_tag>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <vector>
#include <string>
#include <algorithm>
#include <memory>
#include <iterator>

namespace D3DDriver {

struct ShaderMember { int d[4]; };

// 0x4C bytes: the name, four ints, and two vectors.
struct ShaderParameter {
    std::string name;                       // +0x00 (0x1c bytes in VC8)
    int a1c, a20, a24, a28;                 // +0x1c .. +0x28
    std::vector<unsigned char> bytes;       // +0x2c
    std::vector<ShaderMember> members;      // +0x3c

    ShaderParameter& operator=(const ShaderParameter& o) {
        name.assign(o.name, 0, std::string::npos);
        a1c = o.a1c;
        a20 = o.a20;
        a24 = o.a24;
        a28 = o.a28;
        bytes = o.bytes;
        members = o.members;
        return *this;
    }
};

}

// FUNCTION: 0x00872C70 std::_Copy_opt
void* g_copy_opt = (void*)(D3DDriver::ShaderParameter*(*)(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::random_access_iterator_tag>;
