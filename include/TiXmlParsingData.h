#pragma once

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
    TiXmlCursor cursor; // +0x0 own, 4 files [width from tsv]; also: ? curRow
                        // (used, 1 files); overlapped by weaker: ? curCol +0x4
    const char *stamp;  // +0x8 own, 2 files; also: char* stamp (structs.csv, 1 files)
    int tabsize;        // +0xC own, 2 files
};
