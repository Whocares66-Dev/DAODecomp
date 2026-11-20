namespace General {
class SafePointer {
public:
    int pad0;
    void* Assign(void* target);
};
}
namespace Multithreading {
class SynchSafePointer {
public:
    int value;
    SynchSafePointer(General::SafePointer* p);
    SynchSafePointer(const SynchSafePointer& p);
    ~SynchSafePointer();
};
}
namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    int pad0[0x28 / 4];
    General::SafePointer safe28;
    Multithreading::SynchSafePointer TakeModel();
};
}
// FUNCTION: 0x00581180
Multithreading::SynchSafePointer GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer result(&safe28);
    safe28.Assign(0);
    return result;
}

