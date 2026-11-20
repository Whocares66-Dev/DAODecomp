namespace ECMemory {
void __cdecl Free(void* p);
}

namespace GASObjectInterface {
class MemberVisitor {
public:
    virtual ~MemberVisitor() {}
    virtual void vfunction1();
    MemberVisitor* vfunction1(unsigned char flags);
};
}

// FUNCTION: 0x00932020
GASObjectInterface::MemberVisitor* GASObjectInterface::MemberVisitor::vfunction1(unsigned char flags) {
    this->MemberVisitor::~MemberVisitor();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}

