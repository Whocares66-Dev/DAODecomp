// Candidate for 0x007420F0 Command::RespectsHoldPosition. Check: python tools/daocheck.py <this file>

class CRules {
public:
    bool GetBool(unsigned int row, unsigned int type, unsigned int column, unsigned char* out);
};

extern CRules* g_rules;

class Command {
public:
    unsigned short sequence;
    unsigned char type;
    int RespectsHoldPosition();
};

// FUNCTION: 0x007420F0
int Command::RespectsHoldPosition() {
    unsigned int local;
    unsigned char* out = (unsigned char*)&local + 3;
    *out = 0;
    g_rules->GetBool(0x5e, this->type, 0x60ba01ed, out);
    return *out;
}
