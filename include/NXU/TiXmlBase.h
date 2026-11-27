#pragma once
#include "NXU/TiXmlString.h"
#include "NXU/TiXmlParsingData.h"

namespace NXU {
typedef int TiXmlEncoding;
class TiXmlParsingData;

class TiXmlBase {
public:
  struct Entity {
    const char *str;
    unsigned int strLength;
    char chr;
  };
  static Entity entity[5];

  TiXmlBase();
  virtual ~TiXmlBase();
  virtual void Print(void *file, int indent) const = 0;
  virtual const char *Parse(const char *p, TiXmlParsingData *data,
                            int encoding) = 0;
  virtual void StreamOut(TiXmlString *out) = 0;

  static void PutString(const TiXmlString &str, TiXmlString *outString);
  static void PutString(const TiXmlString &str, TiXmlString &out);
  static const char *ReadName(const char *p, TiXmlString *name, int encoding);
  static const char *SkipWhiteSpace(const char *p, int encoding);
  static bool StringEqual(const char *p, const char *tag, bool ignoreCase,
                          int encoding);
  static const char *ReadText(const char *p, TiXmlString *text,
                              bool ignoreWhiteSpace, const char *endTag,
                              bool ignoreCase, int encoding);

  int row;
  int col;
  void *userData;
};
} // namespace NXU
