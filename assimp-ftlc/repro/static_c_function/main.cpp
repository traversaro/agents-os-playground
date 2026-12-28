extern "C" int f(long);
extern "C" int g();
int main() { return f(0) == 0 && g() == 1 ? 0 : 1; }
