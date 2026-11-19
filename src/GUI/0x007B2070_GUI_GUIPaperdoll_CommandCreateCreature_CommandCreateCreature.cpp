class CAppearance {
public:
    CAppearance();
    ~CAppearance();
    int pad[0x1F0 / 4];
    void CopyFrom(const void* src);
};

struct UnkObj200 {
    virtual void unk0(int flags);
};

namespace GUI {
namespace GUIPaperdoll {
class Command {
public:
    Command() : unk04(false) {}
    virtual ~Command() {}
    virtual void Execute();
    virtual void Finish();
    bool unk04;
};

class CommandCreateCreature : public Command {
public:
    CommandCreateCreature(int request, void* source, void* paperdoll, bool flagA, bool flagB);
    virtual ~CommandCreateCreature();
    virtual void Execute();
    virtual void Finish();
private:
    int request;                 // +0x08
    int pad0C;
    CAppearance appearance;      // +0x10
    UnkObj200* unk200;           // +0x200
    void* source;                // +0x204
    void* paperdoll;             // +0x208
    bool flagA;                  // +0x20C
    bool flagB;                  // +0x20D
};
}
}

using namespace GUI::GUIPaperdoll;

// FUNCTION: 0x007B2070
CommandCreateCreature::CommandCreateCreature(int request, void* source, void* paperdoll, bool flagA, bool flagB)
    : request(request), unk200(0), source(source), paperdoll(paperdoll), flagA(flagA), flagB(flagB)
{
    appearance.CopyFrom(*(void**)((char*)source + 0x7b0));
}
