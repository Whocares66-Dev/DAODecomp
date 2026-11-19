// Candidate for 0x00A2A1E0 CResRef::FromWideCString. Check: python tools/daocheck.py <this file>

class CResRef {
public:
    void SetFromWideCString(void* out, unsigned short* name);
    CResRef* FromWideCString(unsigned short* name);
};

// FUNCTION: 0x00A2A1E0
CResRef* CResRef::FromWideCString(unsigned short* name) {
    int buf[17];
    SetFromWideCString((char*)buf + 3, name);
    return this;
}
