namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    void Release();
};
}

namespace GraphicsStructures {
class MeshBuilderGFF {
public:
    virtual ~MeshBuilderGFF();
private:
    Multithreading::SynchSafePointer<int> MeshBuilderGFF_data;
};
}

// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
    this->MeshBuilderGFF_data.Release();
}
