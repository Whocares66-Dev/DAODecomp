#include <vector>

namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter() { f1(pad0); f2(pad0); f3(pad0); f4(pad0); f5(pad0); f6(pad0); f7(pad0); f8(pad0); }
    static void f1(int*); static void f2(int*); static void f3(int*); static void f4(int*);
    static void f5(int*); static void f6(int*); static void f7(int*); static void f8(int*);
    ShaderParameter(const ShaderParameter&);
    ~ShaderParameter();
    ShaderParameter& operator=(const ShaderParameter&);
    int pad0[16];
};

class ShaderParameterList {
public:
    std::vector<ShaderParameter> items;
    void Clear(bool releaseMemory);
};
}

// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory) {
        items.erase(items.begin(), items.end());
        std::vector<ShaderParameter>().swap(items);
    } else {
        if (!items.empty()) {
            items.resize(0);
        }
    }
}
