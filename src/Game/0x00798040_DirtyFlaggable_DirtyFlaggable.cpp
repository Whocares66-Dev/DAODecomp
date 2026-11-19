// Candidate for 0x00798040 DirtyFlaggable::~DirtyFlaggable.

namespace Core {
struct VectorBase {
    template <class T>
    void VectorRemoveValue(T* value);
};
}

class DirtyFlaggable {
public:
    virtual ~DirtyFlaggable();
    virtual void vf04();
    static Core::VectorBase s_registry;
};

// FUNCTION: 0x00798040
DirtyFlaggable::~DirtyFlaggable()
{
    void* local = this;
    s_registry.VectorRemoveValue(&local);
}
