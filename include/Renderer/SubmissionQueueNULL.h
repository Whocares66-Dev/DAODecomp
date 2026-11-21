#pragma once

void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class RenderObject; }
namespace PtrVector_AtOrDefault { extern Graphics::RenderObject* s_default; }
namespace std {
template<class T> struct vector {
    vector(int);
    unsigned size() const { return _First == 0 ? 0u : (unsigned)(_Last - _First); }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return _First[index];
    }
    __forceinline T& AtOrDefault(unsigned index) {
        if (index < size()) return (*this)[index];
        return PtrVector_AtOrDefault::s_default;
    }
    int unk0;
    T* _First;
    T* _Last;
    T* _End;
    void _Tidy() throw();
    void push_back(const T& v);
    ~vector() { _Tidy(); }
};
}
namespace Renderer {
class SubmissionQueue {
public:
    SubmissionQueue(int type);
    virtual ~SubmissionQueue();
    virtual void AddAll(void* items);
    virtual void Submit(unsigned int obj) = 0;
    virtual void Remove(void* objects) = 0;
    virtual void Render(void* drawContext) = 0;
    virtual void Clear() = 0;
};
class SubmissionQueueNULL : public SubmissionQueue {
public:
    SubmissionQueueNULL();
    virtual ~SubmissionQueueNULL();
    virtual void Submit(unsigned int obj);
    virtual void Remove(void* objects);
    virtual void Render(void* drawContext);
    virtual void Clear();
    int pad0[1];
    int f8, fC, f10, f14, f18, f1C;
    std::vector<Graphics::RenderObject*> items;
};
}



