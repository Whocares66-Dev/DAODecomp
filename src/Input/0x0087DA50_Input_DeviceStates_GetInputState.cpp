extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECInput { class IRawInput { public: virtual void vf0(); virtual void vf4(); virtual void GetInputState(unsigned int*, void*); }; }
namespace std { template<class T> class vector { public: int unk0; T* first; T* last; T* end; static T s_default; __forceinline unsigned size() const { if (!first) return 0; return last-first; } __forceinline T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
__forceinline T& operator[](unsigned i) { if (first == 0 || !(i < size())) return s_default; return vec_at(i); } }; }
namespace Input { class DeviceStates { public: int pad0[7]; std::vector<ECInput::IRawInput*> rawInputs; void GetInputState(unsigned int*, void*); }; }
// FUNCTION: 0x0087DA50
void Input::DeviceStates::GetInputState(unsigned int* word, void* out) {
 for (unsigned i=0; i < rawInputs.size(); ++i) rawInputs[i]->GetInputState(word, out);
}



