#include <stddef.h>
#include "GFxVirtualPathIterator.h"  // verified class header (tools/adopt.py)
inline void* operator new(size_t, void* p) throw() { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GFxConstShapeNoStyles; class GFxSwfPathData;

class GFxConstShapeNoStyles { public: GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>* vfunction20(); };
// FUNCTION: 0x0094A1E0
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>* GFxConstShapeNoStyles::vfunction20() {
    GFxConstShapeNoStyles* shape = this;
    GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>* p = (GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>*)GMemory::Alloc(0xa4);
    if (p != 0) {
        ((unsigned int*)p)[1] = 0x56471e89;
        ((unsigned int*)p)[2] = 0x9fe1234a;
        return new (p) GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>((int)shape);
    }
    return 0;
}
