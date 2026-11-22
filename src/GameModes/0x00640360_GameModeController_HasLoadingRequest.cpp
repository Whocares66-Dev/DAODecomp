#include "GameModeRequest.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
class GameModeController {
public:
 int pad0[0x9c/4]; std::vector<GameModeRequest> requestQueue;
 bool HasLoadingRequest();
};
// FUNCTION: 0x00640360
bool GameModeController::HasLoadingRequest() {
 bool result = false;
 for (unsigned i = 0; i < requestQueue.size(); ++i) {
  if (*reinterpret_cast<int*>(requestQueue[i].unk0) == 9) result = true;
 }
 return result;
}
