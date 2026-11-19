namespace GraphicsStructures {
class AttachDependency {
public:
    virtual ~AttachDependency();
};

class ObjectNodeCrust {
public:
    char pad0[0x184];
    AttachDependency* attachDependency;
    void DeleteAttachDependency();
};
}

// FUNCTION: 0x0057B970
void GraphicsStructures::ObjectNodeCrust::DeleteAttachDependency()
{
    if (attachDependency) {
        delete attachDependency;
        attachDependency = 0;
    }
}
