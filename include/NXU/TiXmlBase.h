#pragma once
#include "NXU/TiXmlString.h"
#include "NXU/TiXmlParsingData.h"

namespace NXU
{
class NXU_FILE;
class TiXmlOutStream;
class TiXmlParsingData;

class TiXmlBase
{
  public:
    struct Entity
    {
        const char *str;
        unsigned int strLength;
        char chr;
    };
    static Entity entity[5];
    static const int utf8ByteTable[256]; // the library's (nxustream2)

    TiXmlBase();
    virtual ~TiXmlBase();
    virtual void Print(NXU_FILE *file, int indent) const = 0;
    virtual const char *Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding) = 0;
    virtual void StreamOut(TiXmlOutStream *out) const = 0;

    static void PutString(const TiXmlString &str, TiXmlString *outString);
    static void PutString(const TiXmlString &str, TiXmlString &out);
    static const char *ReadName(const char *p, TiXmlString *name, int encoding);
    static int IsAlpha(unsigned char anyByte, int encoding);    // 0x004B7120
    static int IsAlphaNum(unsigned char anyByte, int encoding); // 0x004B7140
    static const char *ReadText(const char *p, TiXmlString *text, bool ignoreWhiteSpace, const char *endTag,
                                bool ignoreCase, int encoding);

    int row;
    int col;
    void *userData;

  protected:
    static const char *errorString[]; // the library's (nxustream2)
    static const char *SkipWhiteSpace(const char *p, TiXmlEncoding encoding);
    static bool StringEqual(const char *p, const char *tag, bool ignoreCase, TiXmlEncoding encoding);
};
} // namespace NXU
