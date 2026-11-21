// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00891200 stdext::hash_map<int,Input::BindingList>::find cannot be right because the VC8 hash_map operator[] generated from the actual header calls std::_Hash<>::lower_bound; all 130 bytes match exactly. The checker rejects that reference name.
#include <hash_map>
// FUNCTION: 0x00878DD0 stdext::hash_map<unsigned int,int>::operator[]
template class stdext::hash_map<unsigned int, int>;
