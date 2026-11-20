namespace Input {
class StateAnswer {
public:
    int AsInt();
    int pad[2];
};
}

// FUNCTION: 0x00897400
int Input::StateAnswer::AsInt()
{
    if (pad[1] == 3) {
        return 0;
    }
    return pad[0];
}
