// Portable layout probe: every compiler prints the same lines, so the outputs diff cleanly.
#include <cstdio>
#include <cstddef>
#include <cstring>
#include <any>
#include <deque>
#include <exception>
#include <filesystem>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>
struct Bits { int a:3; unsigned b:5; int :0; char c:2; long long d:40; };
struct MixBits { char a:4; int b:4; };
struct Empty {}; struct Empty2 {};
struct EBO : Empty { int x; };
struct MEBO : Empty, Empty2 { int x; };
struct Base { virtual ~Base() {} virtual int f() { return 1; } int a = 0; char c = 0; };
struct Derived : Base { char d = 0; int f() override { return 2; } };
struct NonPod { NonPod() {} int a = 0; char c = 0; };
struct TailReuse : NonPod { char d = 0; };
struct B2 { virtual int g() { return 3; } long long y = 0; };
struct Multi : Base, B2 { int z = 0; };
struct V { virtual ~V() {} int v = 0; };
struct VA : virtual V { int a = 0; }; struct VB : virtual V { int b = 0; };
struct Diamond : VA, VB { int d = 0; };
struct LD { char c; long double l; };
struct LL { char c; long l; };
struct I64 { char c; long long l; };
struct Plain { char a; short b; int c; double d; void* p; float f[3]; };
typedef int (Base::*PMF)(); typedef int Base::*PMD;
#define S(...) std::printf("%-32s %d\n", #__VA_ARGS__, (int)sizeof(__VA_ARGS__));
#define O(T, m) { T t; std::printf("offset %-25s %d\n", #T "." #m, (int)((char*)&t.m - (char*)&t)); }
int main() {
  std::puts("[fundamental]"); S(long) S(long long) S(wchar_t) S(long double) S(size_t) S(void*) S(PMF) S(PMD)
  std::puts("[C structs]"); S(Plain) S(I64) S(LL) S(LD) S(Bits) S(MixBits) O(Plain, d) O(Plain, f)
  std::puts("[C++ classes]"); S(EBO) S(MEBO) S(Base) S(Derived) S(NonPod) S(TailReuse) S(Multi) S(VA) S(Diamond)
  O(Derived, d) O(TailReuse, d) O(Multi, y) O(Multi, z) O(Diamond, b) O(Diamond, d)
  { Base b; Derived d; long long x = 0, y = 0; std::memcpy(&x, (void*)&b, 8); std::memcpy(&y, (void*)&d, 8);
    std::printf("%-32s %s\n", "vptr slot", (x & 0xffffffff) < 4096 && (y & 0xffffffff) < 4096 && x >> 32 == 0 ? "small class id" : "vtable address"); }
  std::puts("[std]"); S(std::string) S(std::string_view) S(std::vector<int>) S(std::vector<bool>) S(std::map<int, int>)
  S(std::unordered_map<int, int>) S(std::list<int>) S(std::deque<int>) S(std::shared_ptr<int>) S(std::unique_ptr<int>)
  S(std::function<void()>) S(std::optional<int>) S(std::variant<int, double>) S(std::any) S(std::mutex)
  S(std::exception) S(std::runtime_error) S(std::exception_ptr) S(std::ostringstream) S(std::filesystem::path)
}
