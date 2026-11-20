void __cdecl operator delete(void*);

namespace Physics {
class IPhysicsTriggerReport {
public:
    virtual ~IPhysicsTriggerReport() {}
    virtual void OnTrigger() = 0;
    IPhysicsTriggerReport* DeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x00423600
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
