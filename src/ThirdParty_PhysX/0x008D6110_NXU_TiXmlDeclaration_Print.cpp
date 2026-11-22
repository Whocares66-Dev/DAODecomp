#include <stdio.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
void nxu_fprintf(FILE*, const char*, ...);

class TiXmlDeclaration {
public:
    void Print(FILE*, int);
    char pad[0x2c];
    TiXmlString version, encoding, standalone;
};
}
// FUNCTION: 0x008D6110
void NXU::TiXmlDeclaration::Print(FILE* file, int depth)
{
    nxu_fprintf(file, "<?xml\t");
    if (version.length()) nxu_fprintf(file, "version=\"%s\" ", version.data());
    if (encoding.length()) nxu_fprintf(file, "encoding=\"%s\"\t", encoding.data());
    if (standalone.length()) nxu_fprintf(file, "standalone=\"%s\"\t", standalone.data());
    nxu_fprintf(file, "?>");
}
