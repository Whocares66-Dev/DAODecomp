#include <vector>
struct ScriptVariable {
    int d[5];
    ScriptVariable& operator=(const ScriptVariable&);
};
// FUNCTION: 0x00702E60 stdext::_Unchecked_move_backward<ScriptVariable*,ScriptVariable*>
ScriptVariable* (*g)(ScriptVariable*, ScriptVariable*, ScriptVariable*) =
    &stdext::_Unchecked_move_backward<ScriptVariable*, ScriptVariable*>;
