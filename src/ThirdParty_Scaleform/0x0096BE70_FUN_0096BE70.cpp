// Candidate for 0x0096BE70 FUN_0096BE70. Check: python tools/daocheck.py <this file>

struct GFxStage2 { char pad0[0x20]; int value20; };
struct GFxStage1 { char pad0[0x1c]; GFxStage2* stage1c; };

class GFxSpriteDef {
public:
    virtual ~GFxSpriteDef();
    char pad0[0x10 - 4];
    GFxStage1* field10;
    int vfunction24();
};

// FUNCTION: 0x0096BE70
int GFxSpriteDef::vfunction24()
{
    return field10->stage1c->value20 + 0xc;
}
