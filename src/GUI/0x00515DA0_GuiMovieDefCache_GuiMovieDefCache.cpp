#include "GFxResource.h"  // verified class header (tools/adopt.py)

namespace ECBase { class ECString; }
class GFxMovieDef;
void operator_delete(void*);
namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class K, class V> class map {
public:
 int unk0; int* head; int size;
 struct iterator { map* owner; int* node; };
 iterator erase(iterator, iterator);
 ~map() { iterator first = {this, (int*)*head}; iterator last = {this, head}; erase(first, last); operator_delete(head); head=0; size=0; }
};
}
template<class T> class SmartPtr { public: T* p; ~SmartPtr() { if (p) p->Release(); } };
class GuiMovieDefCache { public: std::map<ECBase::ECString, GFxMovieDef*> tree; std::wstring name; SmartPtr<GFxResource> movie; ~GuiMovieDefCache(); };
// FUNCTION: 0x00515DA0
GuiMovieDefCache::~GuiMovieDefCache() {}
