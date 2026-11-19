class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion Negate();
};

// FUNCTION: 0x00A38B80
Quaternion Quaternion::Negate() {
    Quaternion q;
    q.x = -x;
    q.y = -y;
    q.z = -z;
    q.w = -w;
    return q;
}
