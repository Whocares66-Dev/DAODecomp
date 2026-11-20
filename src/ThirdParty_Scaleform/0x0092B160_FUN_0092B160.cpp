struct Data98 { char pad[0x50]; unsigned char a:3, first:1, b:1, second:1; };
struct Stub { char pad[0x64]; unsigned char first:1, second:1; unsigned int GetDword_0x20(); };
struct Data9C { char pad[0x11c]; Stub* inner; };
struct GFxEditTextCharacter { char pad0[0x98]; Data98* d98; Data9C* d9c; int vfunction75(); };
// Reads a value when the character's flags allow it.
// FUNCTION: 0x0092B160
int GFxEditTextCharacter::vfunction75() {
    Stub* p = d9c->inner;
    if (!(p ? p->first : d98->first) || (p ? p->second : d98->second)) {
        if (p) return p->GetDword_0x20();
    }
    return -1;
}

