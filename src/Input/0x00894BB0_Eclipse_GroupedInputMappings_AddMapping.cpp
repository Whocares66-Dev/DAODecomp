#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();

class InputMapper { public: static InputMapper* Get(); unsigned int AddEntry(unsigned int*, unsigned int*, std::wstring*, bool*); };
namespace Eclipse { class GroupedInputMappings { public: class GroupedInputs { public: void AddMapperEntries(const unsigned int*, const unsigned int*); }; GroupedInputs* GetAction(std::wstring); void AddMapping(const std::wstring&, unsigned int*, std::wstring*, bool*); }; }
// FUNCTION: 0x00894BB0
void Eclipse::GroupedInputMappings::AddMapping(const std::wstring& name, unsigned int* state, std::wstring* text, bool* flag) {
 unsigned int key = 0;
 unsigned int first = InputMapper::Get()->AddEntry(&key, state, text, flag);
 unsigned int second = 0;
 second = InputMapper::Get()->AddEntry(&second, state, text, flag);
 GetAction(name)->AddMapperEntries(&first, &second);
}


