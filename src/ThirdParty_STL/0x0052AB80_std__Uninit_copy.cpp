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
class GFxMovieView;
template<class T> class GPtr { public: T* pObject; GPtr(const GPtr&); };
namespace Multithreading { template<class T> class SynchSafePointer { public: int p[3]; SynchSafePointer(T*); }; }
class GuiMovieEntry { public: GPtr<GFxMovieView> first; int unk4; Multithreading::SynchSafePointer<int> safePtr; GuiMovieEntry(const GuiMovieEntry&); ~GuiMovieEntry(); };
// FUNCTION: 0x0052AB80 std::_Uninit_copy<GuiMovieEntry*>
void* g_0_0 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GuiMovieEntry*,GuiMovieEntry*>;
void* g_0_1 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*,std::allocator<GuiMovieEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GuiMovieEntry*,GuiMovieEntry*,std::allocator<GuiMovieEntry> >;
void* g_0_2 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GuiMovieEntry*,GuiMovieEntry*>;
void* g_0_3 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*,std::allocator<GuiMovieEntry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GuiMovieEntry*,GuiMovieEntry*,std::allocator<GuiMovieEntry> >;
