// Candidate for 0x00568C00 GraphicsStructures::Dependency::Clear.

namespace ECBase {
class ECString {
public:
    void Assign(void* s);
};
}

extern int DAT_00adef14;

namespace GraphicsStructures {
class Dependency {
public:
    int unk0;
    int unk4;
    int unk8;
    ECBase::ECString text;   // +0xC
    void Clear();
};
}

// FUNCTION: 0x00568C00
void GraphicsStructures::Dependency::Clear()
{
    this->unk4 = 0;
    this->unk8 = 0;
    this->text.Assign(&DAT_00adef14);
}
