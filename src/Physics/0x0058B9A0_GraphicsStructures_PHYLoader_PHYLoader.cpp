// Candidate for 0x0058B9A0 GraphicsStructures::PHYLoader::~PHYLoader.

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GraphicsStructures {
class PHYLoaderPart {
public:
    virtual ~PHYLoaderPart() {}
};

class PHYLoader {
public:
    PHYLoaderPart* part;
    Multithreading::SynchSafePointer<int> sync;
    ~PHYLoader();
};

// FUNCTION: 0x0058B9A0
PHYLoader::~PHYLoader() {
    if (part) {
        delete part;
        part = 0;
    }
}
}
