namespace Input {
class StateAnswer {
public:
    float value;
    int tag;
    float AsFloat();
};
}

// FUNCTION: 0x00897410
float Input::StateAnswer::AsFloat() {
    if (tag == 3) {
        return 0.0f;
    }
    return value;
}
