#include "w.h"
template <class T> W<T>::W(T x) : v(x) {}
template <class T> T W<T>::get() { return v; }
template struct W<int>;
