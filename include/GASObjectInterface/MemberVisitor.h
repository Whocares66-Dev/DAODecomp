#pragma once

#include "../GASObjectInterface.h"

struct GASObjectInterface::MemberVisitor
{
    ~MemberVisitor()
    {
    }
    virtual MemberVisitor *vfunction1(unsigned char flags);
    virtual void Visit(TextRef *, GASValue *, int) = 0;
};
