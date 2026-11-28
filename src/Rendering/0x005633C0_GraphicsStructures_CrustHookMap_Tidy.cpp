namespace ECMemory
{
}

namespace GraphicsStructures
{
class CrustHookMap
{
  public:
    struct Guard
    {
        void *p;
        Guard(void *x)
        {
            p = x;
        }
        ~Guard()
        {
            p = 0;
        }
    };
    struct Iter
    {
        void *cont;
        void *node;
    };
    struct Hooks
    {
        int unk0;
        void *head;
        unsigned int size;
        Iter erase(Iter first, Iter last);
    };
    Hooks hooks;
    char pad0[0x14 - sizeof(Hooks)];
    void *followedObject;
    void DetachObject(void *obj);
    void ClearMapOfOwnedVectors();
    void Tidy();
};
} // namespace GraphicsStructures

// FUNCTION: 0x005633C0
void GraphicsStructures::CrustHookMap::Tidy()
{
    {
        Guard g(this);
        if (followedObject != 0)
            DetachObject(followedObject);
        ClearMapOfOwnedVectors();
    }
    void **lastNode = (void **)hooks.head;
    Iter first = {this, *lastNode};
    Iter last = {this, lastNode};
    hooks.erase(first, last);
    ::operator delete(hooks.head);
    hooks.head = 0;
    hooks.size = 0;
}
