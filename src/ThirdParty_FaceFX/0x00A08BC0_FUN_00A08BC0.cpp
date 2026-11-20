struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

// Copies the pointer and increments its reference count when non-null.
// FUNCTION: 0x00A08BC0
FaceFXRefPtr::FaceFXRefPtr(const FaceFXRefPtr& other) : ptr(other.ptr)
{
    if (ptr)
        ++ptr->refCount->count;
}
