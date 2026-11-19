// Candidate for 0x005B8B50 SoundProjectMap::~SoundProjectMap. Check: python tools/daocheck.py <this file>

template<class T>
class WStringMap {
public:
    WStringMap(T default_value);
    void ClearAndDeleteValues();
    ~WStringMap();
};

class SoundProjectMap {
public:
    SoundProjectMap();
    ~SoundProjectMap();
    WStringMap<void*> map;
};

// FUNCTION: 0x005B8B50
SoundProjectMap::~SoundProjectMap() {
    map.ClearAndDeleteValues();
}
