namespace Multithreading {
class ReferencedObject {
public:
    virtual void Release();
    virtual bool IsReferenced();
};

class SynchSafeDeleteQueue {
public:
    static bool IsStillReferenced(ReferencedObject* obj);
};
}

// FUNCTION: 0x004CAA00
bool Multithreading::SynchSafeDeleteQueue::IsStillReferenced(ReferencedObject* obj)
{
    if (obj != 0) {
        if (!obj->IsReferenced()) {
            return true;
        }
    }
    return false;
}
