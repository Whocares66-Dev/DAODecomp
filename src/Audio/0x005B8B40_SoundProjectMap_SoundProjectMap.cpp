// Candidate for 0x005B8B40 SoundProjectMap::SoundProjectMap. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

template<class T>
class WStringMap {
public:
    WStringMap(T default_value);
};

class SoundProjectMap {
public:
    SoundProjectMap();
    WStringMap<void*> map;
};

// FUNCTION: 0x005B8B40
SoundProjectMap::SoundProjectMap() : map(0) {
}
