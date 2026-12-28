#include <vector>
template <class T> struct V : std::vector<T> { using std::vector<T>::empty; operator bool() const { return !empty(); } };
int main() { V<int> a; return (a || a) ? 1 : 0; }
