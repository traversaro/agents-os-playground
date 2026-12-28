namespace N { struct Property; class I { template <class T> struct Property { T v; }; typedef Property<int> P; }; }
int main() { return 0; }
