bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace Umbra {
class Object {
public:
    void set(int a, bool b);
};
}

namespace Graphics {
class IRenderableNode {
public:
    int pad0[3];
    int stamp;
    int pad1[4];
    void** umbraBlock;
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
};
}

// FUNCTION: 0x0053AD40
void Graphics::IRenderableNode::SyncUmbraProperties(unsigned int oldFlags)
{
    void** blk = this->umbraBlock;
    if (blk != 0) {
        Umbra::Object* a = (Umbra::Object*)blk[0];
        Umbra::Object* b = (Umbra::Object*)blk[1];
        unsigned int flags = this->flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, flags) || MaskedFlagsDiffer(0x100, oldFlags, flags) || MaskedFlagsDiffer(0x200, oldFlags, flags)) {
            bool v = true;
            if (flags & 0x700) {
                v = false;
            }
            a->set(0, v);
            if (b != 0) {
                b->set(0, v);
            }
        }
        if (*(char*)(blk + 3) != 0) {
            flags = this->flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, flags)) {
                a->set(8, (bool)(~(flags >> 4) & 1));
            }
        }
    }
    this->stamp = -1;
}
