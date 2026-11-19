// Candidate for 0x00742080 Command::SetSequence. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Command {
public:
    unsigned short sequence;
    void SetSequence(unsigned short sequence);
};

// FUNCTION: 0x00742080
void Command::SetSequence(unsigned short sequence) {
    this->sequence = sequence;
}
