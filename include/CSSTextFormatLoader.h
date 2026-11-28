#pragma once

#include <stdlib.h>
#include <string.h>
#include "GASObjectInterface/MemberVisitor.h"

struct RefObj
{
    char *text;
    int pad[2];
    int refs;
    int pad2;
    unsigned len;
    void FUN_009802B0();
};

struct TextRef
{
    char **text;
    bool FUN_0091F920(const char *);
};

struct ScaleformObject
{
    char pad[32];
    unsigned color : 24;
    unsigned alpha : 8;
    char pad24[6];
    unsigned short flags;
    __forceinline void SetColor(unsigned c)
    {
        color = c;
        flags |= 1;
    }
    void FUN_009A0C20(const char *, unsigned);
    void FUN_009A0E20(unsigned char);
    void FUN_009A0E80(unsigned char);
    void FUN_009A0280(unsigned char);
    void FUN_009A02A0(unsigned char);
    void FUN_00985A50(float);
    void FUN_00985A80(float);
};

struct Paragraph
{
    char pad[22];
    short indent;
    char pad18[2];
    unsigned short left : 16;
    unsigned short right : 16;
    char pad1e[2];
    int align;
    char pad24[6];
    unsigned short flags;
    __forceinline void SetLeft(float v)
    {
        left = (unsigned)v;
        flags |= 0x10;
    }
    __forceinline void SetRight(float v)
    {
        right = (unsigned)v;
        flags |= 0x20;
    }
    __forceinline void SetIndent(float v)
    {
        indent = (short)v;
        flags |= 4;
    }
    __forceinline void SetAlign(int v)
    {
        flags |= 1;
        align = v;
    }
};

struct Format
{
    char pad[0x30];
    ScaleformObject text;
    Paragraph para;
};

struct CSSTextFormatLoader : public GASObjectInterface::MemberVisitor
{
  public:
    void Visit(TextRef *, GASValue *, int);

    GASEnvironment *env;
    Format *format;
};
