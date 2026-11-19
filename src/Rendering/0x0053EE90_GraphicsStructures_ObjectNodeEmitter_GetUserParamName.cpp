// Candidate for 0x0053EE90 GraphicsStructures::ObjectNodeEmitter::GetUserParamName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace GraphicsStructures {

struct ObjectNodeEmitterUserParamHolder {
    int pad0[0x2f0 / 4];
    std::wstring userParamName;
};

class ObjectNodeEmitter {
public:
    int pad0[0x190 / 4];
    ObjectNodeEmitterUserParamHolder* userParams;
    void GetUserParamName(std::wstring* outWString);
};

}

// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(std::wstring* outWString)
{
    *outWString = userParams->userParamName;
}
