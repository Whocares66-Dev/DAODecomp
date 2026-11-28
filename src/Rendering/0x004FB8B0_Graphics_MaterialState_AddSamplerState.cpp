void __cdecl operator delete(void *) throw();
namespace ECBase
{
class ECString;
}
namespace std
{
struct Node
{
    Node *left, *parent, *right;
    char pad[9];
    char nil;
};
template <class T> struct _Tree
{
    int pad;
    Node *head;
    int size;
    int rest[2];
    Node *_Buynode();
    _Tree()
    {
        head = _Buynode();
        head->nil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        rest[1] = 0;
    }
};
struct string
{
    int pad;
    char buf[16];
    unsigned size, cap;
    string()
    {
        cap = 15;
        size = 0;
        buf[0] = 0;
    }
    ~string() throw()
    {
        if (cap >= 16)
            ::operator delete(*(void **)buf);
        cap = 15;
        size = 0;
        buf[0] = 0;
    }
    string &assign(const string &, unsigned, unsigned);
};
template <class T> struct vector
{
    int pad;
    T *first;
    T *last;
    T *end;
    void push_back(const T &);
};
} // namespace std
namespace std
{
struct wstring
{
    int pad;
    wchar_t buf[8];
    unsigned length, cap;
    string FUN_004C3AE0();
};
} // namespace std
namespace Graphics
{
struct MaterialState;
// ABI transport only: the callers retain MaterialState* in ECX while the
// string pointer is passed on the stack. VC8 passes a POD aggregate on the
// stack under __fastcall, preserving that call sequence and the real names.
struct SamplerTextArgument
{
    ECBase::ECString *text;
};
struct MaterialStateEntry
{
    int samplerStage, samplerState, samplerStateValue;
    bool useSamplerName;
    int samplerIndex;
    std::_Tree<int> samplerIndicesByShader;
    std::string samplerName;
    ~MaterialStateEntry();
};
struct MaterialSamplerState : MaterialStateEntry
{
};
int __fastcall ParseSamplerStateName(MaterialState *, SamplerTextArgument);
unsigned __fastcall ParseSamplerStateValue(MaterialState *, SamplerTextArgument);
struct MaterialState
{
    char pad[0x38];
    std::vector<MaterialSamplerState> samplerStates;
    void AddSamplerState(int, ECBase::ECString *, ECBase::ECString *, std::wstring *);
};
} // namespace Graphics
// FUNCTION: 0x004FB8B0
void Graphics::MaterialState::AddSamplerState(int stage, ECBase::ECString *type, ECBase::ECString *value,
                                              std::wstring *texture)
{
    ECBase::ECString *v = value;
    MaterialSamplerState e;
    if (texture->length == 0)
    {
        e.useSamplerName = false;
        e.samplerStage = stage;
    }
    else
    {
        e.useSamplerName = true;
        e.samplerName.assign(texture->FUN_004C3AE0(), 0, 0xffffffff);
        e.samplerIndex = 0;
        e.samplerStage = 0;
    }
    e.samplerState = ParseSamplerStateName(this, *(SamplerTextArgument *)&type);
    e.samplerStateValue = ParseSamplerStateValue(this, *(SamplerTextArgument *)&v);
    if (e.samplerState != -1 && e.samplerStage != -1)
        samplerStates.push_back(e);
}
