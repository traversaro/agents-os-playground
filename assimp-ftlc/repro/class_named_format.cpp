struct format { int v; format(const char*) : v(0) {} };
int main() { return format("a").v; }
