struct S { S(const char*) {} };
template <class T> int get(const T&) { return 0; }
template <class T> int get(bool&) { return 1; }
int main() { return get<S>(""); }
