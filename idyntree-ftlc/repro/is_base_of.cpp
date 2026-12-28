// std::is_base_of needs only Derived to be complete: Base<X> must not be instantiated
#include <type_traits>
template <class T> struct Traits {};
template <class T> struct Base { typedef typename Traits<T>::Missing Missing; };
struct X { };
int main() { return std::is_base_of<Base<X>, X>::value; }
