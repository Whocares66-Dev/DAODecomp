#include "ScriptVariableKey.h"  // verified class header (tools/adopt.py)

class ScriptVariable { public: ScriptVariableKey id; char pad[12]; };
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* volatile first; T* last; int unkC;
 static T s_default;
 __forceinline unsigned int size() const { T* p = first; return p ? (unsigned int)(last-p) : 0; }
 __forceinline T& operator[](unsigned int i) { if(i < size()) return first[i]; return s_default; }
};
}
class ScriptVariableTable { public: ECBase::ECDynArray<ScriptVariable> byType[13]; void* FindVariable(ScriptVariableKey*, unsigned char); };
// FUNCTION: 0x00702D50
void* ScriptVariableTable::FindVariable(ScriptVariableKey* key, unsigned char variableType) {
 unsigned int typeIndex = variableType;
 for (unsigned int i=0; i < byType[typeIndex].size(); ++i) { if (byType[typeIndex][i].id == key) return &byType[typeIndex][i]; } return 0;
}

