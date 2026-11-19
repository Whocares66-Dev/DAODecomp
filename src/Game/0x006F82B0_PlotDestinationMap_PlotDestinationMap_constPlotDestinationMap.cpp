// Candidate for 0x006F82B0 PlotDestinationMap::PlotDestinationMap(const PlotDestinationMap&).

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
struct map {
    map(const map& other);
    ~map();
    int pad[3];
};
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class PlotDestinationMap {
public:
    PlotDestinationMap(const PlotDestinationMap& source);

    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > map;
    std::wstring defaultKey;
    ECBase::ECDynArray<ECBase::ECString> defaultValue;
};

// FUNCTION: 0x006F82B0
PlotDestinationMap::PlotDestinationMap(const PlotDestinationMap& source)
    : map(source.map), defaultKey(source.defaultKey), defaultValue(source.defaultValue)
{
}
