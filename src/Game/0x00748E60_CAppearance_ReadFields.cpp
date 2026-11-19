// Candidate for 0x00748E60 CAppearance::ReadFields.

class CAppearance {
public:
    char pad0[0x5c];
    bool loaded;
    static void* ReadFromGff3(void* self, void* a, void* b, void* c);
    int ReadFields(void* a, void* b, void* c);
};

// FUNCTION: 0x00748E60
int CAppearance::ReadFields(void* a, void* b, void* c)
{
    ReadFromGff3(this, a, b, c);
    loaded = true;
    return 1;
}
