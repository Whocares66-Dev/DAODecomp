namespace std {
class wstring {
public:
    wchar_t buf[8];
    wchar_t* ptr;
    unsigned size;
    unsigned res;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    void* CreateInstance(void* name);
};
}

namespace Renderer {
class MaterialObjectRef {
public:
    bool SelectSemantic(void* name);
};

class ISubmissionOperation {
public:
    int unk4;
    void* unk8;
    ISubmissionOperation(void* arg);
    virtual ~ISubmissionOperation() {}
    virtual void Execute();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};

class SOMaterialObjectInstanceOverride : public ISubmissionOperation {
public:
    void* instanceOverride;
    bool enabled;
    SOMaterialObjectInstanceOverride(wchar_t* materialObject, wchar_t* unused, wchar_t* semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};
}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F250
Renderer::SOMaterialObjectInstanceOverride::SOMaterialObjectInstanceOverride(wchar_t* materialObject, wchar_t* unused, wchar_t* semantic)
    : ISubmissionOperation((void*)1)
{
    int zero = 0;
    this->instanceOverride = (void*)zero;
    std::wstring s1(materialObject);
    std::wstring s2(unused);
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    void* inst = mgr->CreateInstance(&s1);
    this->instanceOverride = inst;
    if (inst == (void*)zero) {
        this->enabled = zero != 0;
    } else {
        this->enabled = true;
        if (semantic != 0) {
            std::wstring s3(semantic);
            ((MaterialObjectRef*)this->instanceOverride)->SelectSemantic(&s3);
        }
    }
}
