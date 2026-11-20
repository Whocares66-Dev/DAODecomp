namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    class Command {
    public:
        Command() : unk04(false) {}
        Command(int i) : unk04(false), id(i) {}
        virtual ~Command() {}
        virtual void Execute();
        virtual void Finish();
        bool unk04;
        int id;
    };
    class CommandCreateMorph : public Command {
    public:
        CommandCreateMorph(int a, int b, GUIPaperdoll* pd) {
            id = a;
            fc = 0;
            f10 = 0;
            f14 = b;
            f18 = pd;
        }
        virtual ~CommandCreateMorph();
        virtual void Execute();
        virtual void Finish();
        int fc;
        int f10;
        int f14;
        GUIPaperdoll* f18;
    };
    class CommandApplyMorph : public Command {
    public:
        CommandApplyMorph(GUIPaperdoll* pd) : Command(++pd->counter2F4), fc(pd) {
        }
        virtual ~CommandApplyMorph();
        virtual void Execute();
        virtual void Finish();
        GUIPaperdoll* fc;
    };

    void QueueMorphUpdate();
    void AddCommand(Command* c) { cmdList.push_back(c); }

    char pad0[0x58];
    int field58;
    char pad1[0xd8 - 0x5c];
    unsigned char flagD8;
    char pad2[0x2dc - 0xd9];
    std::vector<Command*> cmdList;      // +0x2DC
    CommandCreateMorph* lastMorph;   // +0x2EC
    int field2F0;                    // +0x2F0
    int counter2F4;                  // +0x2F4
};
}

// FUNCTION: 0x00802BF0
void GUI::GUIPaperdoll::QueueMorphUpdate()
{
    if (flagD8 != 0) return;
    CommandCreateMorph* cur = lastMorph;
    if (cur != 0 && !cur->unk04 && cur->f14 == field58) return;
    lastMorph = new CommandCreateMorph(field2F0, field58, this);
    AddCommand(lastMorph);
    AddCommand(new CommandApplyMorph(this));
}
