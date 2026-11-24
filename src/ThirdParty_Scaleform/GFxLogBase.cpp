// GFxLogBase<T>: the SDK's log mixin (gfx/GFxLogBase.h). Each class that derives from it gets its own vftable and
// compiler-made scalar deleting destructor; they are emitted here by explicit instantiation. The deleting destructors
// of the shared-state, stream and environment instantiations are the same function body.
#include "../../include/GFxLogBase.h"

class GASFnCall;
class GFxLoadProcess;
class GFxLoaderImpl;
class GFxLog;
class GFxActionLogger;
class GFxCharacter;
class GASEnvironment;
class GFxSharedStateImpl;
class GFxStream;

template GFxLogBase<GFxLog>::~GFxLogBase();
template GFxLogBase<GFxLoaderImpl>::~GFxLogBase();
template GFxLogBase<GFxLoadProcess>::~GFxLogBase();
template GFxLogBase<GASFnCall>::~GFxLogBase();
template GFxLogBase<GFxActionLogger>::~GFxLogBase();
template GFxLogBase<GFxCharacter>::~GFxLogBase();
template GFxLogBase<GASEnvironment>::~GFxLogBase();
template GFxLogBase<GFxSharedStateImpl>::~GFxLogBase();
template GFxLogBase<GFxStream>::~GFxLogBase();

// FUNCTION: 0x00511010 GFxLogBase<GFxLog>::`scalar deleting destructor'
// FUNCTION: 0x009134E0 GFxLogBase<GFxLoaderImpl>::`scalar deleting destructor'
// FUNCTION: 0x0091DE10 GFxLogBase<GFxLoadProcess>::`scalar deleting destructor'
// FUNCTION: 0x00931790 GFxLogBase<GASFnCall>::`scalar deleting destructor'
// FUNCTION: 0x00934020 GFxLogBase<GFxActionLogger>::`scalar deleting destructor'
// FUNCTION: 0x0097B760 GFxLogBase<GFxCharacter>::`scalar deleting destructor'
// FUNCTION: 0x009134C0 GFxLogBase<GFxSharedStateImpl>::`scalar deleting destructor'
// FUNCTION: 0x00915B40 GFxLogBase<GFxStream>::`scalar deleting destructor'
// FUNCTION: 0x00965C70 GFxLogBase<GASEnvironment>::`scalar deleting destructor'
