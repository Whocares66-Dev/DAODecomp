#include <vector>
#include <algorithm>
#include <utility>
class CClientOptions
{
  public:
    std::vector<std::pair<int, int> > records;
    int VectorIndexOf(const std::pair<int, int> &value);
};
// FUNCTION: 0x005DF7E0
int CClientOptions::VectorIndexOf(const std::pair<int, int> &value)
{
    std::vector<std::pair<int, int> >::iterator it = std::find(records.begin(), records.end(), value);
    if (it == records.end())
        return -1;
    return (int)(it - records.begin());
}
