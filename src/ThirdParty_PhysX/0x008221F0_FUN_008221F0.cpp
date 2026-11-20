void operator delete(void*);

class NxUserRaycastReport {
public:
    virtual ~NxUserRaycastReport() {}
    NxUserRaycastReport* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x008221F0
NxUserRaycastReport* NxUserRaycastReport::DeletingDestructor(unsigned char flags) {
    this->NxUserRaycastReport::~NxUserRaycastReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
