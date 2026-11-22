// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x005FFC50 std::uninitialized_fill_n<CCModule::TagIndexEntry*,unsigned int,CCModule::TagIndexEntry> cannot be right because the real VC8 vector header generates std::vector<CCModule::TagIndexEntry>::_Ufill at this call, and src/ThirdParty_STL/0x005FFC50_std_uninitialized_fill_n.cpp already matches that member. Candidate differs by 0 bytes, score 4 solely from this reference name.
#include <vector>
namespace CCModule { struct TagIndexEntry { char data[136]; }; }
// FUNCTION: 0x00600510 std::vector<CCModule::TagIndexEntry>::_Insert_n
template class std::vector<CCModule::TagIndexEntry>;
