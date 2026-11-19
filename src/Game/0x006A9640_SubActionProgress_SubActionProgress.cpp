// Candidate for 0x006A9640 SubActionProgress::SubActionProgress.

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const T& value);
    ~Attribute();
    char pad[0x10];
};
}

class ClampedUnitFloat {
public:
    void SetValue(float value);
};

class SubActionProgress {
public:
    SubActionProgress();
    int subActionType;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> progress;
    unsigned char interrupted;
};

// FUNCTION: 0x006A9640
SubActionProgress::SubActionProgress()
    : progress(0.0f)
{
    interrupted = 0;
    subActionType = 0;
    ((ClampedUnitFloat*)this)->SetValue(0.0f);
    interrupted = 0;
}
