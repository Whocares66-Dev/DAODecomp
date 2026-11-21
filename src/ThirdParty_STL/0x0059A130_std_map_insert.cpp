// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4; all 420 bytes match exactly using real VC8 map headers and a 12-byte mapped Value, with the single-value insert overload selected by member pointer. Earlier size/range diagnosis was wrong: checker recognizes the continuation and all bytes match. NAME: 0x00597990 std::_Tree_const_iterator<?>::_Inc cannot be right because the real VC8 std::_Tree<>::insert calls const_iterator::_Dec for predecessor traversal, and src/ThirdParty_STL/0x00597990_std__Tree_const_iterator__Inc.cpp already matches that address using the real Iter::_Dec. Only this address-library name mismatch prevents MATCH. Stopped under AGENTS.md zero-byte name-error rule; no fake declaration or header mutation.
#include <map>
#include <string>
struct Value { unsigned int unk0, unk4, unk8; };
typedef std::map<std::wstring, Value> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x0059A130 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
