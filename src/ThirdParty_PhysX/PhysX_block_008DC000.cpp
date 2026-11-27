#include <string.h>
#include "NXU/TiXmlString.h"      // verified class header (tools/adopt.py)
#include "NXU/TiXmlParsingData.h" // verified class header (tools/adopt.py)
#include <stddef.h>

extern int DAT_00B39A68[];
const char *FUN_008DE820(const char *p, char *_value, int *length,
                         int encoding);

struct Buffer {
  void *values[3];
  int unkC[3];
  int id;
};
struct PtrArray {
  void **items;
  int size;
  int capacity;
  void **FUN_008DAA90(void *);
};
struct BufferState {
  void **items;
  int size;
  int capacity;
  void Clear() throw();
  ~BufferState() throw() { Clear(); }
};
namespace GraphicsStructures {
struct Array : BufferState {
  Array(unsigned);
  void FUN_008DAA50(unsigned);
};
} // namespace GraphicsStructures
extern Buffer **DAT_00C3EC30;
extern int DAT_00C3EC34;
int __cdecl FUN_008DC5A0(int, int, int);
// Collects the three values from each buffer and releases the buffers.

namespace NXU {
TiXmlString operator+(const TiXmlString &, const char *);
}
// Constructs a string by appending a C string to an existing string.

extern char DAT_00ADFF52[];

namespace NXU {

typedef int TiXmlEncoding;

class TiXmlDocument {
public:
  void SetError(int err, const char *p, void *data, TiXmlEncoding enc);
};

__declspec(noinline) void TiXmlParsingData::Stamp(const char *p,
                                                  TiXmlEncoding enc) {
  cursor.row = enc;
  cursor.col = (int)p;
}

class TiXmlBase {
public:
  virtual void vf0();
  TiXmlCursor location;
  static const char *SkipWhiteSpace(const char *p, TiXmlEncoding enc);
};

class TiXmlNode : public TiXmlBase {
public:
  TiXmlDocument *GetDocument();
};

class TiXmlUnknown : public TiXmlNode {
public:
  char pad1[0x14];
  TiXmlString value;
  const char *Parse(const char *p, TiXmlParsingData *data,
                    TiXmlEncoding encoding);
};

} // namespace NXU

class TiXmlParsingData;
class TiXmlDocument;
class TiXmlBase {
public:
  virtual ~TiXmlBase();
  virtual void Print(void *, int) const;
  virtual const char *Parse(const char *, TiXmlParsingData *, int);
  static const char *SkipWhiteSpace(const char *, int);
  static bool StringEqual(const char *, const char *, bool, int);
  static bool condenseWhiteSpace;
};
class TiXmlNode : public TiXmlBase {
public:
  TiXmlDocument *GetDocument();
  void LinkEndChild(TiXmlNode *);
  TiXmlNode *FUN_008DEA50(const char *, int);
  char pad[44];
};
class TiXmlDocument : public TiXmlNode {
public:
  void SetError(int, const char *, TiXmlParsingData *, int);
};
class TiXmlText : public TiXmlNode {
public:
  TiXmlText(const char *);
  bool Blank() const;
};
class TiXmlElement : public TiXmlNode {
public:
  const char *FUN_008DEC80(const char *, TiXmlParsingData *, int);
};
// Reads the element's text and child nodes until its closing tag.

// From src/ThirdParty_PhysX/0x008DCCD0_FUN_008DCCD0.cpp
// FUNCTION: 0x008DCCD0
int FUN_008DCCD0(int a, int b, void ***out, int *count, int e) {
  int ok = FUN_008DC5A0(a, b, e);
  if (ok == 0)
    return false;
  GraphicsStructures::Array result(0);
  for (int i = 0; i < DAT_00C3EC34; ++i) {
    if (DAT_00C3EC30[i]) {
      for (int j = 0; j < 3; ++j)
        ((PtrArray *)&result)->FUN_008DAA90(DAT_00C3EC30[i]->values[j]);
      Buffer *p = DAT_00C3EC30[i];
      if (p) {
        DAT_00C3EC30[p->id] = 0;
        ::operator delete(p);
      }
    }
  }
  *count = result.size / 3;
  *out = result.items;
  result.items = 0;
  result.capacity = 0;
  result.size = 0;
  ((GraphicsStructures::Array *)&DAT_00C3EC30)->FUN_008DAA50(0);
  return 1;
}

// From src/ThirdParty_PhysX/0x008DE080_FUN_008DE080.cpp
// FUNCTION: 0x008DE080
NXU::TiXmlString NXU::operator+(const NXU::TiXmlString &a, const char *b) {
  NXU::TiXmlString result;
  unsigned len = strlen(b);
  result.reserve(a.length() + len);
  result.append(a.data(), a.length());
  result.append(b, len);
  return result;
}

// From src/ThirdParty_PhysX/0x008DE120_FUN_008DE120.cpp
// FUNCTION: 0x008DE120
NXU::TiXmlString operator+(const char *a, const NXU::TiXmlString &b) {
  NXU::TiXmlString tmp;
  unsigned n = (unsigned)strlen(a);
  tmp.reserve(b.length() + n);
  tmp.append(a, n);
  tmp.append(b.data(), b.length());
  return tmp;
}

// From src/ThirdParty_PhysX/0x008DE750_NXU_TiXmlUnknown_Parse.cpp
// FUNCTION: 0x008DE750
const char *NXU::TiXmlUnknown::Parse(const char *p, NXU::TiXmlParsingData *data,
                                     NXU::TiXmlEncoding encoding) {
  NXU::TiXmlDocument *doc = GetDocument();
  p = SkipWhiteSpace(p, encoding);
  if (data) {
    data->Stamp(p, encoding);
    location = data->cursor;
  }
  if (!p || !*p || *p != '<') {
    if (doc)
      doc->SetError(10, p, data, encoding);
    return 0;
  }
  p++;
  value.assign(DAT_00ADFF52, 0);
  while (p) {
    if (*p == 0)
      goto e4;
    if (*p == '>')
      goto e5;
    char c = *p;
    value.append(&c, 1);
    p++;
  }
  if (doc)
    doc->SetError(10, 0, 0, encoding);
e4:
  if (*p == '>')
    return p + 1;
  return p;
e5:
  return p + 1;
}

// From src/ThirdParty_PhysX/0x008DEC80_FUN_008DEC80.cpp
// FUNCTION: 0x008DEC80
const char *TiXmlElement::FUN_008DEC80(const char *p, TiXmlParsingData *data,
                                       int encoding) {
  TiXmlDocument *document = GetDocument();
  const char *pWithWhiteSpace = p;
  p = SkipWhiteSpace(p, encoding);
  while (p && *p) {
    if (*p != '<') {
      TiXmlText *textNode = new TiXmlText("");
      if (!textNode) {
        if (document)
          document->SetError(3, 0, 0, encoding);
        return 0;
      }
      if (TiXmlBase::condenseWhiteSpace)
        p = textNode->Parse(p, data, encoding);
      else
        p = textNode->Parse(pWithWhiteSpace, data, encoding);
      if (!textNode->Blank())
        LinkEndChild(textNode);
      else
        delete textNode;
    } else {
      if (StringEqual(p, "</", false, encoding))
        return p;
      TiXmlNode *node = FUN_008DEA50(p, encoding);
      if (node) {
        p = node->Parse(p, data, encoding);
        LinkEndChild(node);
      } else
        return 0;
    }
    pWithWhiteSpace = p;
    p = SkipWhiteSpace(p, encoding);
  }
  if (!p) {
    if (document)
      document->SetError(6, 0, 0, encoding);
  }
  return p;
}

// From src/ThirdParty_PhysX/0x008DEE00_FUN_008DEE00.cpp
// FUNCTION: 0x008DEE00
const char *FUN_008DEE00(const char *p, char *_value, int *length,
                         int encoding) {
  if (encoding == 1)
    *length = DAT_00B39A68[(unsigned char)*p];
  else
    *length = 1;

  if (*length == 1) {
    if (*p == '&')
      return FUN_008DE820(p, _value, length, encoding);
    *_value = *p;
    return p + 1;
  } else if (*length) {
    for (int i = 0; p[i] && i < *length; ++i)
      _value[i] = p[i];
    return p + (*length);
  }
  return 0;
}
