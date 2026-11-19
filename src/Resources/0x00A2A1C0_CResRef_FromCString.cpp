// Candidate for 0x00A2A1C0 CResRef::FromCString. Check: python tools/daocheck.py <this file>

class CResRef {
public:
    void SetFromCString(void* out, char* name);
    void* FromCString(char* name);
};

// FUNCTION: 0x00A2A1C0
void* CResRef::FromCString(char* name) {
    int buf[17];
    SetFromCString((char*)buf + 3, name);
    return this;
}
