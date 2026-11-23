#pragma once
#include "dao_vc8_intrin.h"

class GASFnCall;
class GFxLoadProcess;
class GFxLoaderImpl;
class GFxLog;
class GFxActionLogger;
class GFxCharacter;
class GASEnvironment;
class GFxSharedStateImpl;
class GFxStream;

// Empty non-polymorphic base recorded at offset four in RTTI.
class GFxLogConstants {};

template<class T>
class GFxLogBase : public GFxLogConstants {
public:
    GFxLogBase() {}
    virtual ~GFxLogBase() {}
    virtual bool vf04() { return true; }
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};

template<> inline GFxLogBase<GFxLoadProcess>::GFxLogBase() { _ReadWriteBarrier(); }
