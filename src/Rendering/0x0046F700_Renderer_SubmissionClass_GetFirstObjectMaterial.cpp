// Candidate for 0x0046F700 Renderer::SubmissionClass::GetFirstObjectMaterial.

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    bool empty() const;
};
}

namespace PtrVector_AtOrDefault {
extern void* s_default;
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class ObjBase {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
};

void _invalid_parameter_noinfo();

namespace Renderer {
class SubmissionClass {
public:
    int pad0[4];
    std::vector<void*> objects;
    bool GetFirstObjectMaterial(void** out);
};
}

// FUNCTION: 0x0046F700
bool Renderer::SubmissionClass::GetFirstObjectMaterial(void** out)
{
    std::vector<void*>* v = &objects;
    if (!v->empty()) {
        void** p;
        int n = 0;
        if (v->first == 0 || (n = ((int)v->last - (int)v->first) >> 2) == 0) {
            p = (void**)&PtrVector_AtOrDefault::s_default;
        } else {
            if (!((unsigned int)n > 0u)) {
                _invalid_parameter_noinfo();
            }
            p = v->first;
        }
        ObjBase* o = (ObjBase*)*p;
        void* m = o->unk18();
        if (m != 0) {
            void* r = ((SmartData::Attribute*)m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}
