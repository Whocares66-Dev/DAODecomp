// Candidate for 0x00897420 Input::StateAnswer::SetBool.

namespace Input {
class StateAnswer {
public:
    StateAnswer();
    int AsInt();
    void SetBool(bool value);
    int pad[2];
};
}

// FUNCTION: 0x00897420
void Input::StateAnswer::SetBool(bool value) {
    pad[1] = 0;
    *(bool*)this = value;
}
