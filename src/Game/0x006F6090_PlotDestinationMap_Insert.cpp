namespace ECBase {
struct ECString {
    int pad[1];
};
template <class T>
struct ECDynArray {
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    int pad[4];
};
}

namespace std {
template <class K, class V>
struct pair {
    pair(K* first, V* second);
    ~pair();
    int pad[11];
};
template <class K, class V>
struct map {
    int pad[3];
};
}

class PlotDestinationMap {
public:
    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > map;
    int unk0C[3];
    void* FUN_006F5EA0(void* out, void* p);
    bool Insert(void* tag, void* plots);
};

// FUNCTION: 0x006F6090
bool PlotDestinationMap::Insert(void* tag, void* plots)
{
    int out[3];
    bool r = ((bool*)FUN_006F5EA0(out, &std::pair<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >((ECBase::ECString*)tag, (ECBase::ECDynArray<ECBase::ECString>*)plots)))[8];
    return r;
}
