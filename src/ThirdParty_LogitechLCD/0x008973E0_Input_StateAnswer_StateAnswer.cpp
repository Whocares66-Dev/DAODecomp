// Candidate for 0x008973E0 Input::StateAnswer::StateAnswer.

namespace Input {
class StateAnswer {
public:
    StateAnswer();
    int AsInt();
    int pad[2];
};
}

// FUNCTION: 0x008973E0
Input::StateAnswer::StateAnswer() {
    pad[1] = 3;
}
