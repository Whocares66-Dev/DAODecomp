namespace Animation {
namespace ModelAnimationTree {
class Entry {
public:
    char pad0[0x2e];
    unsigned short unk2E;
    unsigned short GetPlayhead();
};
}
}
// FUNCTION: 0x00811BD0
unsigned short Animation::ModelAnimationTree::Entry::GetPlayhead()
{
    return unk2E;
}
