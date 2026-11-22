#pragma once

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
    virtual ~GFxLogBase() {}
    virtual bool vf04() { return true; }
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};
