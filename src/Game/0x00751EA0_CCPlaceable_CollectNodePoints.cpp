// Candidate for 0x00751EA0 CCPlaceable::CollectNodePoints.

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

void* operator_new(unsigned int size);

struct __declspec(align(16)) AlignedVec {
    float x, y, z, w;
};

class PointObj {
public:
    virtual ~PointObj();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void GetVec(AlignedVec* out);
};

class AnimTrack {
public:
    virtual ~AnimTrack();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C(); virtual void vfA0();
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC(); virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100();
    virtual void vf104(); virtual void vf108(); virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C(); virtual void vf120();
    virtual void vf124();
    virtual int GetCount();
    virtual PointObj* GetPoint(int index);
};

class Holder {
public:
    char pad0[4];
    AnimTrack* track;
};

class AnimationObj {
public:
    char pad0[0x18];
    Holder* holder;
};

class EffectsBase {
public:
    virtual ~EffectsBase();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimationObj* GetAnimation();
};

// keeps its own CCPlaceable: C2065 'effects' : undeclared identifier
class CCPlaceable {
public:
    char pad0[0x70];
    EffectsBase effects;
    char pad1[0x698 - 0x74];
    std::vector<void*> positionList;

    void CollectNodePoints();
};

// FUNCTION: 0x00751EA0
void CCPlaceable::CollectNodePoints()
{
    AnimationObj* anim = effects.GetAnimation();
    if (anim == 0)
        return;
    Holder* holder = anim->holder;
    if (holder->track == 0)
        return;
    AlignedVec v;
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    v.w = 1.0;
    int n = holder->track->GetCount();
    int i = 0;
    if (n > 0) {
        do {
            PointObj* pt = anim->holder->track->GetPoint(i);
            pt->GetVec(&v);
            float r;
            AlignedVec* item = (AlignedVec*)operator_new(0x10);
            if (item != 0) {
                if (v.w != 0.0f)
                    r = 1.0f / v.w;
                else
                    r = 1.0f;
                item->x = r * v.x;
                item->y = r * v.y;
                item->z = r * v.z;
            } else {
                item = 0;
            }
            positionList.push_back(item);
            i++;
        } while (i < n);
    }
}
