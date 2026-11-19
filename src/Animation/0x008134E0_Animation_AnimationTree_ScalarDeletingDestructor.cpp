void operator_delete(void*);

namespace Multithreading {
class SynchSafePointerListBase {
public:
    ~SynchSafePointerListBase();
    int a;
};
}

namespace Animation {
class AnimationTree {
public:
    ~AnimationTree();
    void* ScalarDeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x008134E0
void* Animation::AnimationTree::ScalarDeletingDestructor(unsigned char flags)
{
    char* d = (char*)this - 0x54;
    char* p = d + 0x54;
    ((AnimationTree*)p)->~AnimationTree();
    ((Multithreading::SynchSafePointerListBase*)p)->~SynchSafePointerListBase();
    if (flags & 1) operator_delete(d);
    return d;
}
