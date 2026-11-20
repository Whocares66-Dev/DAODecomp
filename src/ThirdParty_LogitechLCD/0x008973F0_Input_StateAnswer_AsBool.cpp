namespace Input {
class StateAnswer {
public:
    bool value;
    int tag;
    bool AsBool();
};
}

// FUNCTION: 0x008973F0
bool Input::StateAnswer::AsBool() {
    if (tag == 3) {
        return false;
    }
    return value;
}
