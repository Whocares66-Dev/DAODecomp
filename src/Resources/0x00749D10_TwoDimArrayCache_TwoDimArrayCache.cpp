struct MapEntry;
namespace std {
template<class T> struct list {
    ~list() throw();
    void _Tidy() throw();
    int pad[4];
};
template<> struct list<MapEntry> { void _Tidy() throw(); ~list() throw() { _Tidy(); } int pad[4]; };
}
namespace Core {
template<class T> struct ListQueue {
    std::list<T> data;
    ~ListQueue() {}
};
}
namespace AppearanceCache { struct AppearanceEntry; }
struct MapEntry;
struct TwoDimMapHead {
    std::list<MapEntry> data;

};
class TwoDimArrayCache {
public:
    struct Entry;
    virtual AppearanceCache::AppearanceEntry* CreateEntry() = 0;
    virtual ~TwoDimArrayCache();
    void DeleteEntries();
    unsigned int entryLimit;
    Core::ListQueue<Entry*> entryList;
    int pad18;
    TwoDimMapHead entryMapHead;
    void* field2C;
    unsigned int field30, field34;
};
// FUNCTION: 0x00749D10
TwoDimArrayCache::~TwoDimArrayCache() {
    ((TwoDimArrayCache*)((char*)this + 8))->DeleteEntries();
    if (field2C) operator delete(field2C);
    field2C = 0; field30 = 0; field34 = 0;
}

