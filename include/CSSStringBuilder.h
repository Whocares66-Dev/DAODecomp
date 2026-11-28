#pragma once

#include <string.h>
#include "GASObjectInterface/MemberVisitor.h"

class RefObj
{
  public:
    char *text;
    int unk4, unk8, refs;
    void FUN_009802B0();
};

class TextRef
{
  public:
    RefObj *obj;
    bool FUN_0091F920(const char *);
};

class RCPtr
{
  public:
    void FUN_0090F970(const char *);
};

struct CSSStringBuilder : public GASObjectInterface::MemberVisitor
{
  public:
    void Visit(TextRef *, GASValue *, int);

    GASEnvironment *env;
    RCPtr *out;
};
