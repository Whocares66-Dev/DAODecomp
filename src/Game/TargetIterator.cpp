#include "../../include/TargetIterator.h"

namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int count);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    bool empty() const;
    int pad0;
    T* first;
    T* last;
    T* end;
};
}

namespace std {
template<class A, class B, class C> void _Sort(A first, A last, B ideal, C pred);
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

void _invalid_parameter_noinfo();

class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(CCObject* object);
    virtual void CollectCandidates(void* outObjects);
    void* filter;
    static bool LessByScreenX(CCObject* a, CCObject* b);
};

// From src/Game/0x007C4C30_TargetIterator_TargetIterator.cpp
// FUNCTION: 0x007C4C30
TargetIterator::TargetIterator(void* searcher)
{
    unk4 = (int)searcher;
}

// From src/Game/0x007C4C50_TargetIterator_TargetIterator.cpp
// FUNCTION: 0x007C4C50
TargetIterator::~TargetIterator() {}

// From src/Game/0x007C52C0_TargetIterator_StepSortedTarget.cpp
// FUNCTION: 0x007C52C0
int TargetIterator::StepSortedTarget(int step)
{
    std::vector<CCObject*> cands(0);
    CollectCandidates(&cands);
    CCObject** last = cands.last;
    if (cands.first > last)
        _invalid_parameter_noinfo();
    CCObject** first = cands.first;
    if (first > cands.last)
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, AreaObjectsIterator::LessByScreenX);
    if (!cands.empty()) {
        unsigned int sel;
        if (unk4 != -1)
            sel = (unsigned int)(unsigned long)g_clientExoApp->GetObjectById(unk4);
        else
            sel = 0;
        int idx = ((Core*)&cands)->VectorIndexOf<unsigned int>(&sel);
        int r;
        if (((idx + step) > 0 ? (idx + step) : 0) < (cands.first == 0 ? 0 : (int)(cands.last-cands.first))-1)
            r=((idx + step) > 0 ? (idx + step) : 0);
        else
            r=(cands.first == 0 ? 0 : (int)(cands.last-cands.first))-1;
        int size = (cands.first == 0 ? 0 : (int)(cands.last-cands.first));
        CCObject** p;
        if (cands.first == 0 || (unsigned int)r >= (unsigned int)size)
            p = &ECBase::ECDynArray<CCObject*>::s_default;
        else {
            // The checked vector access repeats the size calculation.
            if (!((unsigned int)r < (unsigned int)(cands.first == 0 ? 0 : (int)(cands.last-cands.first))))
                _invalid_parameter_noinfo();
            p = cands.first + r;
        }
        unk4 = ((SmartData::Attribute*)((char*)*p + 4))->Get();
    } else {
        unk4 = -1;
    }
    return unk4;
}

