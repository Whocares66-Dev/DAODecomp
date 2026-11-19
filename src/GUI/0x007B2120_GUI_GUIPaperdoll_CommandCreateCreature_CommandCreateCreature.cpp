// Candidate for 0x007B2120 GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature

class CAppearance {
public:
    int pad[0x1F0 / 4];
    ~CAppearance();
};

struct UnkObj200 {
    virtual void unk0(int flags);
};

namespace GUI {
namespace GUIPaperdoll {
class Command {
public:
    virtual ~Command() {}
    virtual void Execute();
    virtual void Finish();
};

class CommandCreateCreature : public Command {
public:
    virtual ~CommandCreateCreature();
    virtual void Execute();
    virtual void Finish();
private:
    int pad04[3];
    CAppearance appearance;      // +0x10
    UnkObj200* unk200;           // +0x200
};
}
}

using namespace GUI::GUIPaperdoll;

// FUNCTION: 0x007B2120
GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature()
{
    if (unk200) {
        unk200->unk0(1);
    }
}
