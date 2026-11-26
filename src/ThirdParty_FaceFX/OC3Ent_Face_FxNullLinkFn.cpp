
namespace OC3Ent {
namespace Face {

struct FxNullLinkFnEntry {
    float first;
    float second;
};

class FxNullLinkFn {
public:
    char pad0[0x30];
    FxNullLinkFnEntry* table;
    float vfunction8(int index);
};

}
}

// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace OC3Ent { namespace Face {
class FxActor {
public:
    ~FxActor();
    FxActor* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

// From src/ThirdParty_FaceFX/0x00A11050_FUN_00A11050.cpp
// FUNCTION: 0x00A11050
float OC3Ent::Face::FxNullLinkFn::vfunction8(int index)
{
    return this->table[index].second;
}

// From src/ThirdParty_FaceFX/0x00A11A70_OC3Ent_Face_FxNullLinkFn_scalardeletingdestructor.cpp
// FUNCTION: 0x00A11A70
OC3Ent::Face::FxActor* OC3Ent::Face::FxActor::vfunction3(unsigned char flags)
{
    this->~FxActor();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x3c);
    return this;
}
