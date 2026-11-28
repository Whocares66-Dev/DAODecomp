#pragma once

namespace NXU
{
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
