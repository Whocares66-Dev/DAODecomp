#pragma once

#include <string.h>
#include <GASEnvironment.h>

class RefObj { public: char* text; int unk4, unk8, refs; void FUN_009802B0(); };

class TextRef { public: RefObj* obj; bool FUN_0091F920(const char*); };

class RCPtr { public: void FUN_0090F970(const char*); };

class GASValue { public: TextRef* FUN_00983980(TextRef*, GASEnvironment*, int) const; };

class GASObjectInterface { public: struct MemberVisitor { public: virtual ~MemberVisitor(); virtual void FUN_009AD3E0(TextRef*, GASValue*, int) = 0; }; };

struct CSSStringBuilder : public GASObjectInterface::MemberVisitor {
public:

    void FUN_009AD3E0(TextRef*, GASValue*, int);

    GASEnvironment* env;
    RCPtr* out;
};


