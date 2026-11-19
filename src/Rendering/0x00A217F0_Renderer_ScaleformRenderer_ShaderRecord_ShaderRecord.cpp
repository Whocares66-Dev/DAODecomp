// Candidate for 0x00A217F0 Renderer::ScaleformRenderer::ShaderRecord::ShaderRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    SynchSafePointer(int initial);
};
}

namespace Renderer {
namespace ScaleformRenderer {
class ShaderRecord {
public:
    Multithreading::SynchSafePointer<int> sync;
    ShaderRecord();
};

// FUNCTION: 0x00A217F0
ShaderRecord::ShaderRecord() : sync(0) {}
}
}
