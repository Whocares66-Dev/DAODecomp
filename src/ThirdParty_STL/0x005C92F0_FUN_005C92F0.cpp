// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, all 707 bytes match. NAME: 0x00478030 std::_Tree_const_iterator<?>::_Inc cannot be right because the actual VC8 headers declare this as std::_Tree<...>::const_iterator::_Inc; byte-identical real-header instantiation calls that nested method. Explicit specialization of wstring destructor produced exact bytes.
#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
struct Value { int unk0[6]; std::wstring text; };
// Erases a tree element and restores red-black balance.
// FUNCTION: 0x005C92F0 std::_Tree::erase
template class std::map<int, Value>;
