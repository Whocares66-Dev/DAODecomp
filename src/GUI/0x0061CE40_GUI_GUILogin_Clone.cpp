namespace GUI {

class GUILogin {
public:
    GUILogin(const GUILogin& other);
    char pad0[0x30c];
    GUILogin* Clone();
};

}

// FUNCTION: 0x0061CE40
GUI::GUILogin* GUI::GUILogin::Clone() {
    return new GUILogin(*this);
}
