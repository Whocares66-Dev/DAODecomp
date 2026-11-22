#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include "Elem16.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* pointer; int count; int extra;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
struct Object;
struct Ops { void* unused; void (__fastcall *release)(Object*, int); };
struct Object { int pad[2]; Ops* ops; };
struct Ref { Object* p; int pad; ~Ref() { if (p) p->ops->release(p, 0); } };
struct GuiMovieEntry { Ref ref; Multithreading::SynchSafePointer<int> safe; };
// FUNCTION: 0x0052B370 std::vector<GuiMovieEntry>::erase
template std::vector<GuiMovieEntry>::iterator std::vector<GuiMovieEntry>::erase(std::vector<GuiMovieEntry>::iterator);
template std::vector<GuiMovieEntry>::iterator std::vector<GuiMovieEntry>::erase(std::vector<GuiMovieEntry>::iterator, std::vector<GuiMovieEntry>::iterator);
