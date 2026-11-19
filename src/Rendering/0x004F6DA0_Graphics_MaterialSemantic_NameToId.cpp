namespace std {
class wstring {
public:
    wchar_t pad[14];
    ~wstring();
};

template<class K, class V>
struct map {
    V* FUN_006003E0(const K& key);
    unsigned char insert(const K& key, V* value);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace Graphics {
class MaterialSemantic {
public:
    static int NameToId(const void* name);
    static int s_nextNameId;
};
}

// FUNCTION: 0x004F6DA0
int Graphics::MaterialSemantic::NameToId(const void* name)
{
    static std::map<std::wstring, unsigned int> s_idsByName;
    std::wstring lower = ((String*)name)->ToLowerAscii();
    int id = *(int*)s_idsByName.FUN_006003E0(lower);
    if (id != -1)
        return id;
    if (s_idsByName.insert(lower, (unsigned int*)&s_nextNameId)) {
        int r = s_nextNameId + 1;
        s_nextNameId = r;
        return r - 1;
    }
    return -1;
}
