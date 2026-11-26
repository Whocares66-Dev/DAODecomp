// Candidate for 0x004D0030 ECResMan::ResourceMap::Add.

namespace ECResMan {

struct Pair {
    int first;
    int second;
};

struct InsertResult {
    int iter0;
    int iter1;
    bool ok;
};

class ResourceMap {
public:
    bool Add(const int& key, const int& val);
    InsertResult FUN_004CDB50(const Pair& p);
};

}

// FUNCTION: 0x004D0030
bool ECResMan::ResourceMap::Add(const int& key, const int& val)
{
    Pair p;
    p.first = key;
    p.second = val;
    return FUN_004CDB50(p).ok;
}
