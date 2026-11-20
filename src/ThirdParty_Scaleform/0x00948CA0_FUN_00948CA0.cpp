#include <stddef.h>
inline void* operator new(size_t, void* p) throw() { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GFxShapeNoStyles; class GFxPathData;
template<class Shape, class PathData> class GFxVirtualPathIterator { public: GFxVirtualPathIterator(Shape* shape); };
class GFxShapeNoStyles { public: GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>* vfunction20(); };
// FUNCTION: 0x00948CA0
GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>* GFxShapeNoStyles::vfunction20() {
    GFxShapeNoStyles* shape = this;
    GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>* p = (GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>*)GMemory::Alloc(0x74);
    if (p != 0) {
        ((unsigned int*)p)[1] = 0x56471e89;
        ((unsigned int*)p)[2] = 0x9fe1234a;
        return new (p) GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>(shape);

    }
    return 0;
}

