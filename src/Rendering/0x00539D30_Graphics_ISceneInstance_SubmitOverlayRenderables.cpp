#include "Graphics/IAnimatable.h"
namespace GraphicsStructures { class Object; }
namespace Graphics { class IRenderable; }

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
    struct const_iterator {
        const vector* _Mycont; T* _Myptr;
        const_iterator(T* p, const vector* v) {
            if (!(v != 0 && v->_Myfirst <= p && p <= v->_Mylast)) _invalid_parameter_noinfo();
            _Mycont = v; _Myptr = p;
        }
        int operator-(const const_iterator& b) const { return _Myptr - b._Myptr; }
    };
    const_iterator begin() { return const_iterator(_Myfirst, this); }
    const_iterator end() { return const_iterator(_Mylast, this); }
};
template<class A, class B> struct pair { pair(); A first; B second; };
template<class T> struct list {
    struct iterator { const list* container; void* node; };
};
template<class It, class Diff, class Pred> void _Sort(It first, It last, Diff ideal, Pred pred);
}

namespace Graphics { bool __cdecl CompareRenderablesByZDescending(IRenderable* a, IRenderable* b); }

namespace std {
template<class It, class Pred> __forceinline void sort(It first, It last, Pred pred) {
    _Sort(first._Myptr, last._Myptr, last-first, pred);
}
}
namespace ECBase {
template<class T> class ECList {
public:
    int unk0;
    void* head;
    unsigned int size;
    T defaultValue;
    typedef std::pair<typename std::list<T>::iterator, bool> Iterator;
    T* GetFirst(Iterator* iterator);
    T* GetNext_0xC(Iterator* iterator);
};
}

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();
    virtual void AddAll(void* v);
    virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void Clear();
};
}
namespace Graphics {
class IRenderable {
public:
    virtual void UpdateTransforms(int force);
    virtual void* vf04();
    virtual IAnimatable* GetAnimatable();
};
class IBaseObject {
public:
    virtual ~IBaseObject(); virtual void GetMemoryFootprint(int*, int*); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual unsigned int GetFlags();
};
class ICamera {
public:
    virtual ~ICamera(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual Renderer::SubmissionQueue* GetSubmissionQueue(int unused);
};
}
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x24];
    ECBase::ECList<GraphicsStructures::Object*> objects;
    int pad1[0x11];
    std::vector<IRenderable*> pendingObjects;
    ECBase::ECList<GraphicsStructures::Object*>* GetObjects();
    bool SubmitOverlayRenderables(ICamera* target);
};
}

// FUNCTION: 0x00539D30
bool Graphics::ISceneInstance::SubmitOverlayRenderables(ICamera* target)
{
    Renderer::SubmissionQueue* queue = 0;
    if (objects.size == 0) {
        return false;
    }

    unsigned int count;
    ECBase::ECList<GraphicsStructures::Object*>* objectList = GetObjects();
    ECBase::ECList<GraphicsStructures::Object*>::Iterator position;
    GraphicsStructures::Object* object = *objectList->GetFirst(&position);
    while (position.second) {
        // Object's IRenderable interface starts at +4.
        ((IRenderable*)((char*)object + 4))->UpdateTransforms(0);
        object = *objectList->GetNext_0xC(&position);
    }

    queue = target->GetSubmissionQueue(0);
    queue->Clear();
    IRenderable** first = pendingObjects._Myfirst;
    if (first != 0) {
        count = ((char*)pendingObjects._Mylast - (char*)first) >> 2;
        if (count != 0) {
            std::sort(pendingObjects.begin(), pendingObjects.end(), CompareRenderablesByZDescending);

            IRenderable** renderables;
            first = pendingObjects._Myfirst;
            if (first != 0 && (unsigned)(pendingObjects._Mylast - first) > 0) {
                if (first > pendingObjects._Mylast) {
                    _invalid_parameter_noinfo();
                }
                if (first >= pendingObjects._Mylast) {
                    _invalid_parameter_noinfo();
                }
                renderables = first;
            } else {
                renderables = 0;
            }

            for (unsigned int i = 0; i < count; ++i) {
                IRenderable* renderable = renderables[i];
                char* objectBase = (char*)renderable->GetAnimatable();
                // Object's IBaseObject interface starts at +8.
                if (((IBaseObject*)(objectBase + 8))->GetFlags() & 1) {
                    queue->AddAll(((IRenderable*)(objectBase + 4))->vf04());
                }
            }
        }
    }
    return true;
}
