#pragma once

namespace NXU
{
enum TiXmlEncoding
{
    TIXML_ENCODING_UNKNOWN,
    TIXML_ENCODING_UTF8,
    TIXML_ENCODING_LEGACY
};

struct TiXmlCursor
{
    int row;
    int col;
};

class TiXmlParsingData
{
  public:
    void Stamp(const char *now, int encoding);
    TiXmlCursor cursor;
    const char *stamp;
    int tabsize;
};
} // namespace NXU
