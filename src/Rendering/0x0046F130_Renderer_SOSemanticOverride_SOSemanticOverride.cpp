// MaterialSemantic.h omits the wide-string constructor used by this operation.
// Use the header's array bound for the storage type while adding that overload.
#define pad pad[14]; wstring(const wchar_t*); typedef wchar_t WideStorage
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#undef pad

namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    ISubmissionOperation(void* arg);

    int unk4;
    void* unk8;
};

class SOSemanticOverride : public ISubmissionOperation {
public:
    SOSemanticOverride(wchar_t* semantic);
    virtual void ExecuteOnObject();
    virtual void Get();

    int fieldC;
    int field10;
    int field14;
};
}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg) { unk4 = 0; unk8 = arg; }

// FUNCTION: 0x0046F130
Renderer::SOSemanticOverride::SOSemanticOverride(wchar_t* semantic)
    : ISubmissionOperation((void*)1)
{
    field10 = 0;
    fieldC = -1;
    std::wstring name(semantic);
    field14 = Graphics::MaterialSemantic::NameToId(name);
}
