// Candidate for 0x00A2F1F0 ScriptCache::~ScriptCache.

namespace std {
struct wstring {
    ~wstring();
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    int pad0[4];
    void Clear();
    ~ECDynArray();
};
}

class ScriptCache {
public:
    ECBase::ECDynArray<unsigned int> preloaded;
    std::wstring extension;
    ~ScriptCache();
};

// FUNCTION: 0x00A2F1F0
ScriptCache::~ScriptCache() {
    preloaded.Clear();
}
