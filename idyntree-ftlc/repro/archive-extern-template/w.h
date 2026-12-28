#pragma once
template <class T> struct W { T v; W(T); T get(); };
extern template struct W<int>;
