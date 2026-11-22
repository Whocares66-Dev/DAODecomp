// Candidate for 0x0058F690 GraphicsStructures::ReadExport

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// StructReader supplies abbreviated auxiliary types. Use the full shared
// declarations for the template view and string values returned here.
#include "StdWString.h"
#define TemplateView ReaderTemplateView
#define wstring ReaderWString
#include "Gff4/StructReader.h"
#undef wstring
#undef TemplateView

namespace std {
template<class T>
class vector {
public:
    int pad;
    T* first;
    T* last;
    unsigned int size();
    __forceinline T* begin() const { return first; }
    __forceinline T* end() const { return last; }
    __forceinline unsigned int inline_size() const { return first == 0 ? 0 : last - first; }
    void resize(unsigned int n);
    T* back();
};
}

namespace InputMapper {
struct Entry;
}

// Value-return forms of the reader calls used by this VC2005 caller.
typedef Gff4::TemplateView (Gff4::StructReader::*TemplateValueReader)();
typedef std::wstring (Gff4::StructReader::*StringValueReader)(unsigned int, const std::wstring&);
typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int*);
class Stub {
public:
    void* GetDword_0x0();
};

class GraphicsStructures {
public:
    struct ModelExport;
    bool ReadExport(Gff4::StructReader* structReader, void* nodeBlueprint);
};

struct GraphicsStructures::ModelExport {
    std::wstring name;
    unsigned int colour;
    unsigned int type;
    unsigned int field;
};

typedef GraphicsStructures::ModelExport ModelExport;

struct ExportOwner {
    char pad0[0x80];
    std::vector<ModelExport> vec;
};

__forceinline unsigned int ReadExportDword(Gff4::StructReader* reader, unsigned int id, const unsigned int& zero) {
    void* field = (reader->*reinterpret_cast<TemplateValueReader>(&Gff4::StructReader::GetTemplateView))().FindFieldById(id);
    return reader->ReadDword(static_cast<unsigned int*>(field), const_cast<unsigned int*>(&zero));
}

// FUNCTION: 0x0058F690
bool GraphicsStructures::ReadExport(Gff4::StructReader* structReader, void* nodeBlueprint)
{
    Gff4::StructReader* reader = structReader;
    unsigned int type = ReadExportDword(reader, 0x185e, 0);
    unsigned int zero;
    if (type != 4 && type != 5) {
        if (type != 0x21 && type != 0x22 && type != 0x23) {
            char* nb = (char*)nodeBlueprint + 0x10c;
            unsigned int count = ((std::vector<InputMapper::Entry>*)nb)->size();
            ((std::vector<ModelExport>*)nb)->resize(count + 1);
            ModelExport* __restrict e = ((std::vector<ModelExport>*)nb)->back();
            e->type = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(0x17a4, std::wstring());
            e->colour = (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(0x17a5, &(zero = 0));
            e->field = (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(0x1882, &(zero = 0));
        } else {
            Stub* stub = (Stub*)((char*)this + 0x24);
            unsigned int count;
            {
                register std::vector<ModelExport>* v = &((ExportOwner*)stub->GetDword_0x0())->vec;
                count = v->inline_size();
            }
            ((ExportOwner*)stub->GetDword_0x0())->vec.resize(count + 1);
            ModelExport* __restrict e = ((ExportOwner*)stub->GetDword_0x0())->vec.back();
            e->type = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(0x17a4, std::wstring());
            e->colour = ReadExportDword(reader, 0x17a5, zero = 0);
            e->field = ReadExportDword(reader, 0x1882, zero = 0);
        }
    }
    return true;
}
