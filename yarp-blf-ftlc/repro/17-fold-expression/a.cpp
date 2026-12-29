#include <type_traits>
template <class... A> bool m() { return (std::is_constructible_v<int, A&&...> || (sizeof(A) && ...)); }
int main() { return m<int>() ? 0 : 1; }
