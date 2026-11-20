namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};

template<class K, class V> struct map {
    void find(void* outResult, void* key);
};
}

void __cdecl _invalid_parameter_noinfo();

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x28 - 12];
    void* value;
};

struct Iter {
    TreeNode* volatile first;
    TreeNode* volatile second;
    __forceinline TreeNode* operator->() const { TreeNode* h=first; if (!h) _invalid_parameter_noinfo(); TreeNode* n=second; if (n == h->parent) _invalid_parameter_noinfo(); return n; }
};
struct FindResult { Iter it; bool found; };

class TreeBase {
public:
    int unk0;
    TreeNode* head;
    unsigned size;
};

template<class T>
class WStringMap : public TreeBase {
public:
    void* Find(void* key);
};

// FUNCTION: 0x005B8060
template<class T>
void* WStringMap<T>::Find(void* key)
{
    FindResult r;
    ((std::map<std::wstring, T>*)this)->find(&r, key);
    if (!r.found) {
        return 0;
    }
    return r.it->value;
}

template void* WStringMap<void*>::Find(void* key);
