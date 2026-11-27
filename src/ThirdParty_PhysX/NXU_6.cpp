#include <string.h>
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "TiXmlParsingData.h" // verified class header (tools/adopt.py)
#include "TiXmlString.h"      // verified class header (tools/adopt.py)

namespace NXU {
char *EnumToString(int value);
}

namespace NXU {
char StringToEnum(char *, int *);
}

namespace NXU {
const char *fstring(float, int);
class SchemaBlock {
public:
  char pad0[0x28];
  int unk28;
  void add(int, const char *, ...);
  void store(const float *value, const char *name, bool attribute);
};
} // namespace NXU

namespace NXU {
struct ConvexEntry {
  const char *name;
};
struct Collection {
  int pad0[12];
  ConvexEntry **first;
  ConvexEntry **volatile last;
};
class CustomCopy {
public:
  Collection *collection;
  ConvexEntry *getConvexMeshDescFromName(const char *name);
};
} // namespace NXU

#pragma intrinsic(strlen)

namespace NXU {

class TiXmlNode {
public:
  void CopyTo(TiXmlNode *target) const;
  char pad0[0xc];
  int userData;
  char pad1[0x20 - 0x10];
  TiXmlString value;
};

} // namespace NXU

class TiXmlDocument;

class TiXmlNode {
public:
  virtual ~TiXmlNode() {}
  int unk4[3];
  TiXmlNode *parent;
  int unk14;
  TiXmlNode *firstChild;
  TiXmlNode *lastChild;
  int unk20;
  TiXmlNode *prev;
  TiXmlNode *next;
  void LinkEndChild(TiXmlNode *node);
};

namespace NXU {

struct TiXmlAttributeLink {
  char pad0[0x14];
  int *f14;
  int *f18;
};

class TiXmlAttribute {
public:
  char pad0[0x20];
  TiXmlAttributeLink *link;

  void *Next();
};

} // namespace NXU

namespace NXU {
void nxu_fprintf(FILE *, const char *, ...);

class TiXmlDeclaration {
public:
  void Print(FILE *, int);
  char pad[0x2c];
  TiXmlString version, encoding, standalone;
};
} // namespace NXU

extern char DAT_00B39704[];

int FUN_008C1A60(void *f, const char *fmt, ...);

namespace NXU {
class TiXmlUnknown {
public:
  char pad0[0x20];
  char *unk20;
  void Print(FILE *cfile, int depth) const;
};
} // namespace NXU

namespace NXU {

class TiXmlDocument {
public:
  TiXmlDocument();
  void CopyTo(TiXmlDocument *target);
  TiXmlDocument *Clone();
  char pad0[0x48];
};

} // namespace NXU

namespace NXU {
class TiXmlBase {
public:
  static void PutString(const TiXmlString &, TiXmlString *);
};
void nxu_fprintf(FILE *, const char *, ...);
class TiXmlText : public TiXmlBase {
public:
  char pad0[0x20];
  TiXmlString value;
  char pad1[8];
  bool cdata;
  void Print(FILE *cfile, int depth) const;
};
} // namespace NXU

namespace NXU {

class TiXmlElement {
public:
  TiXmlElement(char *value);
  TiXmlElement *Clone();
  void CopyTo(TiXmlElement *target);
  char *Value() { return field20 + 8; }

  int pad0[8];
  char *field20;
  int pad1[(0x50 - 0x24) / 4];
};

} // namespace NXU

void *operator new(unsigned int size);

namespace NXU {

class ImportMemoryReadBuffer {
public:
  int unk0;
  unsigned char *cursor; // +0x4
  unsigned char readByte();
};

} // namespace NXU

namespace NXU {
class HullLibrary {
public:
  void BringOutYourDead(const float *verts, unsigned int vcount, float *overts,
                        unsigned int &ocount, unsigned int *indices,
                        unsigned int indexcount);
};
} // namespace NXU

extern const char *DAT_00c14f60[];

void TiXmlParsingData::Stamp(const char *pError, int encoding) {
  cursor.row = encoding;
  cursor.col = 0;
}

class TiXmlDocument {
public:
  void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
  char pad0[0x2c];
  bool error;
  int errorId;
  TiXmlString errorDesc;
  int unk38;
  TiXmlCursor errorLocation;
};

// From src/ThirdParty_PhysX/0x0089D680_NXU_EnumToString.cpp
// FUNCTION: 0x0089D680 NXU::EnumToString
char *NXU::EnumToString(int value) {
  char *result = 0;
  switch (value) {
  case 1:
    result = "NX_MF_FLIPNORMALS";
    break;
  case 2:
    result = "NX_MF_16_BIT_INDICES";
    break;
  case 4:
    result = "NX_MF_HARDWARE_MESH";
    break;
  }
  return result;
}

// From src/ThirdParty_PhysX/0x0089D910_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D910 NXU::StringToEnum
char NXU::StringToEnum(char *value, int *result) {
  char matched = 0;
  if (value != 0) {
    if (_stricmp(value, "NX_TIMESTEP_FIXED") == 0) {
      *result = 0;
      matched = 1;
    } else if (_stricmp(value, "NX_TIMESTEP_VARIABLE") == 0) {
      *result = 1;
      matched = 1;
    }
  }
  return matched;
}

// From src/ThirdParty_PhysX/0x008BA850_NXU_SchemaBlock_store.cpp
// FUNCTION: 0x008BA850
void NXU::SchemaBlock::store(const float *value, const char *name,
                             bool attribute) {
  struct Values {
    float x, y, z, w;
  };
  Values v = {value[0], value[1], value[2], value[3]};
  if (attribute) {
    add(1, " %s=\"%s %s %s %s\"", name, fstring(v.x, 0), fstring(v.y, 0),
        fstring(v.z, 0), fstring(v.w, 0));
  } else {
    int count = unk28 + 1;
    for (int i = 0; i < count; ++i)
      add(0, "  ");
    add(0, "<%s>%s %s %s %s</%s>\r\n", name, fstring(v.x, 0), fstring(v.y, 0),
        fstring(v.z, 0), fstring(v.w, 0), name);
  }
}

// From
// src/ThirdParty_PhysX/0x008BC670_NXU_CustomCopy_getConvexMeshDescFromName.cpp
// FUNCTION: 0x008BC670
NXU::ConvexEntry *NXU::CustomCopy::getConvexMeshDescFromName(const char *name) {
  ConvexEntry *result = 0;
  Collection *c = collection;
  if (c && name) {
    unsigned int i = 0;
    if (i < (unsigned int)(c->last - c->first)) {
      ConvexEntry **p = *(ConvexEntry * *volatile *)&c->first;
      do {
        ConvexEntry *entry = *p;
        if (strcmp(entry->name, name) == 0) {
          result = entry;
          break;
        }
        ++i;
        ++p;
      } while (i < (unsigned int)(c->last - c->first));
    }
  }
  return result;
}

// From src/ThirdParty_PhysX/0x008D5F10_NXU_TiXmlNode_CopyTo.cpp
// FUNCTION: 0x008D5F10
void NXU::TiXmlNode::CopyTo(TiXmlNode *target) const {
  const char *s = value.data();
  target->value.assign(s, (unsigned)strlen(s));
  target->userData = userData;
}

// From src/ThirdParty_PhysX/0x008D5F50_NXU_TiXmlNode_LinkEndChild.cpp
// FUNCTION: 0x008D5F50
void TiXmlNode::LinkEndChild(TiXmlNode *node) {
  node->parent = this;
  node->prev = lastChild;
  node->next = 0;
  if (lastChild) {
    lastChild->next = node;
  } else {
    firstChild = node;
  }
  lastChild = node;
}

// From src/ThirdParty_PhysX/0x008D6090_NXU_TiXmlAttribute_Next.cpp
// FUNCTION: 0x008D6090
void *NXU::TiXmlAttribute::Next() {
  NXU::TiXmlAttributeLink *p = link;
  if (*p->f18 == 0 && *p->f14 == 0) {
    return 0;
  }
  return p;
}

// From src/ThirdParty_PhysX/0x008D6110_NXU_TiXmlDeclaration_Print.cpp
// FUNCTION: 0x008D6110
void NXU::TiXmlDeclaration::Print(FILE *file, int depth) {
  nxu_fprintf(file, "<?xml\t");
  if (version.length())
    nxu_fprintf(file, "version=\"%s\" ", version.data());
  if (encoding.length())
    nxu_fprintf(file, "encoding=\"%s\"\t", encoding.data());
  if (standalone.length())
    nxu_fprintf(file, "standalone=\"%s\"\t", standalone.data());
  nxu_fprintf(file, "?>");
}

// From src/ThirdParty_PhysX/0x008D6190_NXU_TiXmlUnknown_Print.cpp
// FUNCTION: 0x008D6190
void NXU::TiXmlUnknown::Print(FILE *cfile, int depth) const {
  if (depth > 0) {
    do {
      FUN_008C1A60(cfile, DAT_00B39704);
      depth = depth - 1;
    } while (depth != 0);
  }
  FUN_008C1A60(cfile, "<%s>", this->unk20 + 8);
}

// From src/ThirdParty_PhysX/0x008D6A90_NXU_TiXmlDocument_Clone.cpp
// FUNCTION: 0x008D6A90
NXU::TiXmlDocument *NXU::TiXmlDocument::Clone() {
  NXU::TiXmlDocument *clone = new NXU::TiXmlDocument();
  if (!clone) {
    return 0;
  }
  this->CopyTo(clone);
  return clone;
}

// From src/ThirdParty_PhysX/0x008D6C80_NXU_TiXmlText_Print.cpp
// FUNCTION: 0x008D6C80
void NXU::TiXmlText::Print(FILE *cfile, int depth) const {
  if (cdata) {
    nxu_fprintf(cfile, "\n");
    for (int i = 0; i < depth; ++i)
      nxu_fprintf(cfile, "\t\t");
    nxu_fprintf(cfile, "<![CDATA[");
    nxu_fprintf(cfile, "%s", value.data());
    nxu_fprintf(cfile, "]]>\n");
  } else {
    TiXmlString buffer;
    TiXmlBase::PutString(value, &buffer);
    nxu_fprintf(cfile, "%s", buffer.data());
  }
}

// From src/ThirdParty_PhysX/0x008D7500_NXU_TiXmlElement_Clone.cpp
// FUNCTION: 0x008D7500
NXU::TiXmlElement *NXU::TiXmlElement::Clone() {
  NXU::TiXmlElement *clone = new NXU::TiXmlElement(Value());
  if (!clone)
    return 0;
  CopyTo(clone);
  return clone;
}

// From src/ThirdParty_PhysX/0x008D8840_NXU_ImportMemoryReadBuffer_readByte.cpp
// FUNCTION: 0x008D8840
unsigned char NXU::ImportMemoryReadBuffer::readByte() {
  unsigned char *p = this->cursor;
  unsigned char v = *p;
  this->cursor = p + 1;
  return v;
}

// From src/ThirdParty_PhysX/0x008D9D90_NXU_HullLibrary_BringOutYourDead.cpp
// FUNCTION: 0x008D9D90
void NXU::HullLibrary::BringOutYourDead(const float *verts, unsigned int vcount,
                                        float *overts, unsigned int &ocount,
                                        unsigned int *indices,
                                        unsigned int indexcount) {
  unsigned int *used = (unsigned int *)malloc(sizeof(unsigned int) * vcount);
  memset(used, 0, sizeof(unsigned int) * vcount);

  ocount = 0;

  for (unsigned int i = 0; i < indexcount; i++) {
    unsigned int v = indices[i];
    if (used[v]) {
      indices[i] = used[v] - 1;
    } else {
      indices[i] = ocount;
      overts[ocount * 3 + 0] = verts[v * 3 + 0];
      overts[ocount * 3 + 1] = verts[v * 3 + 1];
      overts[ocount * 3 + 2] = verts[v * 3 + 2];
      ocount++;
      used[v] = ocount;
    }
  }

  free(used);
}

// From src/ThirdParty_PhysX/0x008DE6E0_NXU_TiXmlDocument_SetError.cpp
// FUNCTION: 0x008DE6E0
void TiXmlDocument::SetError(int err, const char *loc, TiXmlParsingData *data,
                             int enc) {
  if (!error) {
    errorId = err;
    error = true;
    const char *description = DAT_00c14f60[err];
    errorDesc.assign(description, strlen(description));
    errorLocation.col = -1;
    errorLocation.row = -1;
    if (loc && data) {
      data->Stamp(loc, enc);
      errorLocation = data->cursor;
    }
  }
}
