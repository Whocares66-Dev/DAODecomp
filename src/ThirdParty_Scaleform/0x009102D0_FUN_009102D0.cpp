namespace ECMemory {
void Free(void*);
}

class GASExecuteTag {
public:
    virtual ~GASExecuteTag() {}
    virtual void vf04() = 0;
    GASExecuteTag* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x009102D0
GASExecuteTag* GASExecuteTag::DeletingDestructor(unsigned char flags) {
    this->GASExecuteTag::~GASExecuteTag();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
