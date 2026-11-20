namespace Input {
class StateAnswer {
public:
    int value;
    int tag;
    void SetInt(int value);
};
}

// FUNCTION: 0x00897430
void Input::StateAnswer::SetInt(int value) {
    this->tag = 1;
    this->value = value;
}
