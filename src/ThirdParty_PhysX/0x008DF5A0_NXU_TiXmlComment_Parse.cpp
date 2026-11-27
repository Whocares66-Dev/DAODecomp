// NXU::TiXmlComment::Parse: parses "<!-- ... -->" into the node's value.
#include <string.h>
#include "NXU/TiXmlString.h"      // verified class header (tools/adopt.py)
#include "NXU/TiXmlParsingData.h" // verified class header (tools/adopt.py)
namespace NXU {

class TiXmlDocument;
class TiXmlBase {
public:
  virtual ~TiXmlBase();
  virtual void Print(void *file, int indent) = 0;
  virtual const char *Parse(const char *p, TiXmlParsingData *data,
                            int encoding) = 0;
  virtual void StreamOut() = 0;
  int row;
  int col;
  static const char *SkipWhiteSpace(const char *p, int encoding);
  static bool StringEqual(const char *p, const char *endTag, bool ignoreCase,
                          int encoding);
  static const char *ReadText(const char *in, TiXmlString *text,
                              bool ignoreWhiteSpace, const char *endTag,
                              bool ignoreCase, int encoding);
};
class TiXmlDocument {
public:
  void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
};
} // namespace NXU
namespace NXU {
class TiXmlNode : public TiXmlBase {
public:
  char pad0[0x20 - 12];
  TiXmlString value;
  TiXmlDocument *GetDocument();
};
class TiXmlComment : public TiXmlNode {
public:
  virtual ~TiXmlComment();
  virtual void Print(void *file, int indent);
  virtual const char *Parse(const char *p, TiXmlParsingData *data,
                            int encoding);
  virtual void StreamOut();
};
} // namespace NXU

static __forceinline int Len(const char *s) {
  const char *q = s + 1;
  char c;
  do {
    c = *s++;
  } while (c);
  return s - q;
}

// FUNCTION: 0x008DF5A0
const char *NXU::TiXmlComment::Parse(const char *p, TiXmlParsingData *data,
                                     int encoding) {
  TiXmlDocument *document = GetDocument();
  value.assign("", 0);
  p = SkipWhiteSpace(p, encoding);
  if (data) {
    data->Stamp(p, encoding);
    row = data->cursor.row;
    col = data->cursor.col;
  }
  const char *startTag = "<!--";
  const char *endTag = "-->";
  if (!StringEqual(p, startTag, false, encoding)) {
    document->SetError(11, p, data, encoding);
    return 0;
  }
  p += strlen(startTag);
  return ReadText(p, &value, false, endTag, false, encoding);
}
