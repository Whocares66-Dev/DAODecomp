namespace std {
struct wstring {
    wchar_t* ptr;
    unsigned size;
    unsigned res;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialSemantic {
public:
    static int NameToId(const std::wstring& name);
};
}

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
