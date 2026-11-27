#include "ScaleformAtlasReader.h"
#include "StringMap.h"
#include "WideStringStream.h"
#include "XMLParser2/XMLAttributes.h"

namespace std {
template <> wistream &wistream::operator>>(float &);
}

// From src/GUI/0x005265E0_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x005265E0
ScaleformAtlasReader::ScaleformAtlasReader(void *xmlName, void *atlasTable,
                                           void *textureNames)
    : XMLParser2::SimpleXMLBuilder(xmlName, true, (void *)0) {
  this->atlasTable = (ScaleformAtlasMap *)atlasTable;
  this->textureNames = (ECBase::ECDynArray<ECBase::ECString> *)textureNames;
}

// From src/GUI/0x00526620_ScaleformAtlasReader_ScaleformAtlasReader.cpp
// FUNCTION: 0x00526620
ScaleformAtlasReader::~ScaleformAtlasReader() {}

// From src/GUI/0x00526E80_ScaleformAtlasReader_StartElement.cpp
// FUNCTION: 0x00526E80
void ScaleformAtlasReader::StartElement(const ECBase::ECString &elementName,
                                        XMLParser2::XMLAttributes &attributes) {
  StringMap<ECBase::ECString, ECBase::ECString> *attrMap =
      reinterpret_cast<StringMap<ECBase::ECString, ECBase::ECString> *>(
          &attributes);
  if (const_cast<ECBase::ECString &>(elementName) == L"AtlasTexture") {
    textureNames->push_back(*attrMap->FindOrDefault(L"Name"));
  } else if (const_cast<ECBase::ECString &>(elementName) == L"SourceTexture") {
    WideStringStream ss;
    ss.ResetWideStringStream(*attrMap->FindOrDefault(L"OffsetAndScale"));
    Range5 rec;
    rec.a = 0.0f;
    rec.b = 0.0f;
    rec.idx = -1;
    rec.c = 0.0f;
    rec.d = 0.0f;
    rec.idx = (int)textureNames->InlineSize() - 1;
    std::wistream *is = &ss.stream;
    is->operator>>(rec.a);
    is->operator>>(rec.b);
    is->operator>>(rec.c);
    is->operator>>(rec.d);
    atlasTable->Insert(*attrMap->FindOrDefault(L"Name"), rec);
  }
}
