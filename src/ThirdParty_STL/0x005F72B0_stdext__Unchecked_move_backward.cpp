#include <vector>
#include <string>
#include <algorithm>
#include <utility>
struct PrereqItem { int pad[1]; };
struct AddInXmlEntry { std::wstring w0; std::wstring w1; std::wstring w2; std::wstring w3; std::wstring w4; std::wstring w5; std::wstring w6; std::wstring w7; std::wstring w8; std::wstring w9; std::wstring w10; std::wstring w11; std::wstring w12; int unk16C[6]; std::wstring w13; std::wstring w14; std::wstring w15; std::wstring w16; std::wstring w17; std::wstring w18; std::wstring w19; std::wstring w20; std::wstring w21; std::wstring w22; std::vector<PrereqItem> prereqs; int unk2AC[6]; AddInXmlEntry(); AddInXmlEntry& operator=(const AddInXmlEntry&); ~AddInXmlEntry(); bool operator==(const AddInXmlEntry&) const; bool operator<(const AddInXmlEntry&) const; };
// FUNCTION: 0x005F72B0 stdext::_Unchecked_move_backward<AddInXmlEntry*,AddInXmlEntry*>
AddInXmlEntry* (*g)(AddInXmlEntry*,AddInXmlEntry*,AddInXmlEntry*) = &stdext::_Unchecked_move_backward<AddInXmlEntry*,AddInXmlEntry*>;
