namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};

template<class T>
struct vector {
    vector(unsigned int count);
    ~vector();
    int pad[4];
};

struct TreeNode {
    TreeNode* a0;
    TreeNode* a4;
    TreeNode* a8;
    char pad[9];
    char isNil;
};

struct _Tree {
    int unk0;
    TreeNode* head;
    unsigned int size;
    int unk0C;
    int unk10;
    TreeNode* _Buynode();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialPassTemp : public MaterialBuilderTemp {
public:
    MaterialPassTemp();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void SetName(const std::wstring& name);
    virtual void SetVertexShader(const std::wstring& value);
    virtual void SetPixelShader(const std::wstring& value);
    virtual void SetEffectID(void* id);
    virtual void AddParam(void* p);
    virtual void AddInternalParam(void* p);
    virtual void AddRequiredStream(const std::wstring& name);
    virtual ~MaterialPassTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);

    std::wstring unk8;
    std::wstring vertexShader;
    std::wstring unk40;
    std::wstring unk5C;
    std::wstring unk78;
    std::vector<unsigned int> unk94;
    std::vector<unsigned int> unkA4;
    std::vector<std::wstring> unkB4;
    std::vector<std::wstring> unkC4;
    std::_Tree unkD4;
    int unkE8;
};
}

// FUNCTION: 0x0050C3F0
Graphics::MaterialPassTemp::MaterialPassTemp() : MaterialBuilderTemp(0x10), unk94(0), unkA4(0), unkB4(0), unkC4(0)
{
    std::_Tree* t = &unkD4;
    t->head = t->_Buynode();
    t->head->isNil = 1;
    t->head->a4 = t->head;
    t->head->a0 = t->head;
    t->head->a8 = t->head;
    t->size = 0;
    t->unk10 = 0;
    unkE8 = 0;
}
