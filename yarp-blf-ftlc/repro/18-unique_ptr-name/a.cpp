#include <vector>
namespace D {
template <class T> struct unique_ptr {
    unique_ptr() {}
    unique_ptr(unique_ptr&&) {}
    template <class U> unique_ptr& operator=(unique_ptr<U>&&) { return *this; }
    unique_ptr& operator=(unique_ptr&&) { return *this; }
};
}
int main() { std::vector<D::unique_ptr<int>> v; v.insert(v.begin(), D::unique_ptr<int>()); return v.size() == 1 ? 0 : 1; }
