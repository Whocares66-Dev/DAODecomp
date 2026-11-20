// Candidate for 0x00486640 OnlineFeatures::QueueGameRecord.

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

class OnlineRecPart {
public:
    OnlineRecPart();
    void Set(void* value);
    char d[64];
};

struct OnlineRec84 {
    OnlineRecPart first;
    OnlineRecPart second;
    int value;
};

class OnlineFeatures {
public:
    void QueueGameRecord(void* first, void* second, int* value);
private:
    char pad0[0x6CE8];
    std::vector<OnlineRec84> recs;
};

// FUNCTION: 0x00486640
void OnlineFeatures::QueueGameRecord(void* first, void* second, int* value)
{
    OnlineRec84 rec;
    rec.first.Set(first);
    rec.second.Set(second);
    rec.value = *value;
    recs.push_back(rec);
}
