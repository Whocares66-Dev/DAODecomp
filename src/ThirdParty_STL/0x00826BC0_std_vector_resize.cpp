#include <vector>
namespace Physics {
struct ShapeUserRecord {
    int data[3];
    ShapeUserRecord();
    ~ShapeUserRecord();
};
}
// FUNCTION: 0x00826BC0 std::vector<Physics::ShapeUserRecord>::resize
template class std::vector<Physics::ShapeUserRecord>;
