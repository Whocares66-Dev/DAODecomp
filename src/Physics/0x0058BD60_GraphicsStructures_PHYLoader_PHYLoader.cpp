namespace Multithreading {
template <class T>
class SynchSafePointer;

template <>
class SynchSafePointer<void> {
public:
    SynchSafePointer(const SynchSafePointer<void>& other);
    void Release();
};

template <class T>
class SynchSafePointer : public SynchSafePointer<void> {
public:
    SynchSafePointer(const SynchSafePointer& other) : SynchSafePointer<void>(other) {}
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
    PHYLoader(Multithreading::SynchSafePointer<int> safePointer, int a2);
    ~PHYLoader();
};

// FUNCTION: 0x0058BD60
PHYLoader::PHYLoader(Multithreading::SynchSafePointer<int> safePointer, int a2)
    : part(0), sync(safePointer) {
}
}
