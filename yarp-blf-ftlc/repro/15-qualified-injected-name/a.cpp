namespace n { struct T { void run(); }; }
void n::T::T::run() {}
int main() { n::T().run(); }
