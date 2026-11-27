// Candidate for 0x0058F690 GraphicsStructures::ReadExport

#include "GraphicsStructures/ModelExport.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "StdWString.h"
#include "Gff4/StructReader.h"
#include <vector>

namespace InputMapper {
struct Entry;
}

// Value-return forms of the reader calls used by this VC2005 caller.
typedef Gff4::TemplateView (Gff4::StructReader::*TemplateValueReader)();
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(
    unsigned int, const ECBase::ECString &);
typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int,
                                                             unsigned int *);
#include "Stub.h"
#include "GraphicsStructures/ModelHierarchyReader.h"

typedef GraphicsStructures::ModelExport ModelExport;

struct ExportOwner {
  char pad0[0x80];
  std::vector<ModelExport> vec;
};

__forceinline unsigned int ReadExportDword(Gff4::StructReader *reader,
                                           unsigned int id,
                                           const unsigned int &zero) {
  void *field = (reader->*reinterpret_cast<TemplateValueReader>(
                              &Gff4::StructReader::GetTemplateView))()
                    .FindFieldById(id);
  return reader->ReadDword(static_cast<unsigned int *>(field),
                           const_cast<unsigned int *>(&zero));
}

// FUNCTION: 0x0058F690
bool GraphicsStructures::ModelHierarchyReader::ReadExport(
    Gff4::StructReader *structReader, void *nodeBlueprint) {
  Gff4::StructReader *reader = structReader;
  unsigned int type = ReadExportDword(reader, 0x185e, 0);
  unsigned int zero;
  if (type != 4 && type != 5) {
    if (type != 0x21 && type != 0x22 && type != 0x23) {
      std::vector<ModelExport> *nb =
          reinterpret_cast<std::vector<ModelExport> *>((char *)nodeBlueprint +
                                                       0x10c);
      unsigned int count = nb->size();
      nb->resize(count + 1);
      ModelExport *__restrict e = &nb->back();
      e->variableType = type;
      e->name = (reader->*reinterpret_cast<StringValueReader>(
                              &Gff4::StructReader::ReadWStringById))(
          0x17a4, ECBase::ECString());
      e->controllerType = (reader->*reinterpret_cast<DwordValueReader>(
                                        &Gff4::StructReader::ReadDwordById))(
          0x17a5, &(zero = 0));
      e->valueIndex = (reader->*reinterpret_cast<DwordValueReader>(
                                    &Gff4::StructReader::ReadDwordById))(
          0x1882, &(zero = 0));
    } else {
      Stub *stub = (Stub *)((char *)this + 0x24);
      unsigned int count = ((ExportOwner *)stub->GetDword_0x0())->vec.size();
      ((ExportOwner *)stub->GetDword_0x0())->vec.resize(count + 1);
      ModelExport *__restrict e =
          &((ExportOwner *)stub->GetDword_0x0())->vec.back();
      e->variableType = type;
      e->name = (reader->*reinterpret_cast<StringValueReader>(
                              &Gff4::StructReader::ReadWStringById))(
          0x17a4, ECBase::ECString());
      e->controllerType = ReadExportDword(reader, 0x17a5, zero = 0);
      e->valueIndex = ReadExportDword(reader, 0x1882, zero = 0);
    }
  }
  return true;
}
