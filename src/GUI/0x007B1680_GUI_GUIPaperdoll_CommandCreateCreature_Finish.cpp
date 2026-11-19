#include <windows.h>

class CAppearance {
public:
    CAppearance();
    ~CAppearance();
    int pad[0x1F0 / 4];
    void CopyFrom(const void* src);
};

class AnimBase {
public:
    bool HasAnyLodSlot();
};

class AnimHolder {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual AnimBase* GetAnim();
};

struct UnkObj200 {
    virtual void unk0(int flags);
};

class LodManager {
public:
    void Update(float deltaTime);
};
extern LodManager g_lodManager;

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

// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (unk04) {
        AnimBase* a = ((AnimHolder*)((char*)unk200 + 0x70))->GetAnim();
        if (a->HasAnyLodSlot()) {
            do {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = ((AnimHolder*)((char*)unk200 + 0x70))->GetAnim();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        unk04 = false;
    }
}
