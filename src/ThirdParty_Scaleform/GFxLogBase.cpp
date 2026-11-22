#include "../../include/GFxLogBase.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

void __cdecl operator delete(void*);

namespace ECMemory {
void __cdecl Free(void*);
}

class GFxActionLogger;

void operator delete(void*);

class GFxCharacter {};

// From src/ThirdParty_Scaleform/0x00511010_FUN_00511010.cpp
// FUNCTION: 0x00511010
template<class T>
GFxLogBase<T>* GFxLogBase<T>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<T>::~GFxLogBase();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}

template GFxLogBase<GFxLog>* GFxLogBase<GFxLog>::DeletingDestructor(unsigned char);

// From src/ThirdParty_Scaleform/0x009134E0_FUN_009134E0.cpp
// FUNCTION: 0x009134E0
GFxLogBase<GFxLoaderImpl>* GFxLogBase<GFxLoaderImpl>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxLoaderImpl>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x0091DE10_FUN_0091DE10.cpp
// FUNCTION: 0x0091DE10
GFxLogBase<GFxLoadProcess>* GFxLogBase<GFxLoadProcess>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxLoadProcess>::~GFxLogBase();
    if (flags & 1) ECMemory::Free(this);
    return this;
}

// From src/ThirdParty_Scaleform/0x00931790_FUN_00931790.cpp
// FUNCTION: 0x00931790
GFxLogBase<GASFnCall>* GFxLogBase<GASFnCall>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GASFnCall>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x00934020_FUN_00934020.cpp
// FUNCTION: 0x00934020
GFxLogBase<GFxActionLogger>* GFxLogBase<GFxActionLogger>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxActionLogger>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x0097B760_FUN_0097B760.cpp
// FUNCTION: 0x0097B760
GFxLogBase<GFxCharacter>* GFxLogBase<GFxCharacter>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxCharacter>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// Emit the remaining log-base specializations recorded by RTTI.
template class GFxLogBase<GASEnvironment>;
template class GFxLogBase<GFxSharedStateImpl>;
template class GFxLogBase<GFxStream>;

// FUNCTION: 0x009134C0 GFxLogBase<GFxSharedStateImpl>::`scalar deleting destructor'
// FUNCTION: 0x00915B40 GFxLogBase<GFxStream>::`scalar deleting destructor'
// FUNCTION: 0x00965C70 GFxLogBase<GASEnvironment>::`scalar deleting destructor'
