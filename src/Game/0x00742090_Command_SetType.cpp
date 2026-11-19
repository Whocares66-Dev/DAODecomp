// Candidate for 0x00742090 Command::SetType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Command {
public:
    char unk0;
    char unk1;
    unsigned char type;
    void SetType(unsigned char t);
};

// FUNCTION: 0x00742090
void Command::SetType(unsigned char t) {
    type = t;
}
