#include <stdio.h>
#include <string.h>

namespace NXU {

class TiXmlString {
public:
    void assign(const char* s, unsigned n);
    char* rep;
};

FILE* nxu_fopen(const char* name, const char* mode, int a, int b);
void nxu_fclose(FILE* f);

class TiXmlDocument {
public:
    bool LoadFile(const char* filename, int a2, int a3, int a4);
    bool FUN_008D68C0(FILE* f, int a4);
    void SetError(int err, const char* a, const char* b, int c);
    char pad0[0x20];
    TiXmlString name;
};

}

// FUNCTION: 0x008D7590
bool NXU::TiXmlDocument::LoadFile(const char* filename, int a2, int a3, int a4)
{
    this->name.assign(filename, (unsigned)strlen(filename));
    const char* fname = this->name.rep + 8;
    FILE* f = nxu_fopen(fname, "rb", a2, a3);
    if (f != 0) {
        bool r = this->FUN_008D68C0(f, a4);
        nxu_fclose(f);
        return r;
    }
    this->SetError(2, 0, 0, 0);
    return false;
}
