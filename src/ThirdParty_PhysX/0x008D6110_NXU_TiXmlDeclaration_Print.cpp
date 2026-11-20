#include <stdio.h>
namespace NXU {
void nxu_fprintf(FILE*, const char*, ...);
struct TiXmlString { struct Rep { int size; int capacity; char data[1]; }; Rep* rep_; };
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
    if (version.rep_->size) nxu_fprintf(file, "version=\"%s\" ", version.rep_->data);
    if (encoding.rep_->size) nxu_fprintf(file, "encoding=\"%s\"\t", encoding.rep_->data);
    if (standalone.rep_->size) nxu_fprintf(file, "standalone=\"%s\"\t", standalone.rep_->data);
    nxu_fprintf(file, "?>");
}
