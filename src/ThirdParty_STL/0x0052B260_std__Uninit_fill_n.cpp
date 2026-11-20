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

struct GuiMovieEntry { int data[5]; GuiMovieEntry(const GuiMovieEntry& other); ~GuiMovieEntry(); };
// FUNCTION: 0x0052B260 std::_Uninit_fill_n<GuiMovieEntry*>
void* g_0_0 = (void*)(void(*)(GuiMovieEntry*,unsigned int,const GuiMovieEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GuiMovieEntry*,unsigned int,GuiMovieEntry>;
void* g_0_1 = (void*)(void(*)(GuiMovieEntry*,unsigned int,const GuiMovieEntry&,std::allocator<GuiMovieEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GuiMovieEntry*,unsigned int,GuiMovieEntry,std::allocator<GuiMovieEntry> >;
void* g_0_2 = (void*)(void(*)(GuiMovieEntry*,unsigned int,const GuiMovieEntry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GuiMovieEntry*,unsigned int,GuiMovieEntry>;
void* g_0_3 = (void*)(void(*)(GuiMovieEntry*,unsigned int,const GuiMovieEntry&,std::allocator<GuiMovieEntry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GuiMovieEntry*,unsigned int,GuiMovieEntry,std::allocator<GuiMovieEntry> >;

