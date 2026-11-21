// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x004FF6C0 std::uninitialized_fill_n<Graphics::MaterialTextureDeclaration*,unsigned int,Graphics::MaterialTextureDeclaration> cannot be right because the VC8 vector::_Insert_n calls vector::_Ufill, and the existing matched source 0x004FF6C0_std_uninitialized_fill_n.cpp instantiates vector::_Ufill. Zero bytes differ; only this reference name fails. Specialized std::wstring destructor declaration restored the exception state and exact bytes.
#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
namespace Graphics { class MaterialTextureDeclaration { public: MaterialTextureDeclaration(); MaterialTextureDeclaration(const MaterialTextureDeclaration&); int parameterNameId; std::wstring prefix; std::wstring suffix; unsigned defaultNameId; }; }
// FUNCTION: 0x004FFF30 std::vector<Graphics::MaterialTextureDeclaration>::_Insert_n
template class std::vector<Graphics::MaterialTextureDeclaration>;
