#include <memory>

namespace D3DDriver {
struct ShaderConstant {
    int pad0;
    char* data;
    int pad8[3];
    int length;
    unsigned int capacity;
    ~ShaderConstant() {
        if (capacity >= 0x10)
            ::operator delete(data);
        capacity = 0xf;
        length = 0;
        *(char*)&data = 0;
    }
};
}

// FUNCTION: 0x00871B70 std::allocator<D3DDriver::ShaderConstant>::destroy
template class std::allocator<D3DDriver::ShaderConstant>;
