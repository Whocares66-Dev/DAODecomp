#include "ECBase/ECString.h"
// Candidate for 0x0053EE90 GraphicsStructures::ObjectNodeEmitter::GetUserParamName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



namespace GraphicsStructures {

struct ObjectNodeEmitterUserParamHolder {
    int pad0[0x2f0 / 4];
    ECBase::ECString userParamName;
};

class ObjectNodeEmitter {
public:
    int pad0[0x190 / 4];
    ObjectNodeEmitterUserParamHolder* userParams;
    void GetUserParamName(ECBase::ECString* outWString);
};

}

// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(ECBase::ECString* outWString)
{
    *outWString = userParams->userParamName;
}
