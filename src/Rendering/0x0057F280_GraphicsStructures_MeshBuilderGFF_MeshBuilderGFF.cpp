namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
};
}

namespace GraphicsStructures {
class MeshBuilderGFF {
public:
    MeshBuilderGFF(void* owner);
    virtual ~MeshBuilderGFF();
private:
    Multithreading::SynchSafePointer<int> MeshBuilderGFF_data;
    int unk8;
    void* unk0C;
};
}

// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void* owner)
    : MeshBuilderGFF_data(0)
{
    this->unk0C = owner;
}
