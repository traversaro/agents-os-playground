template <class D> class P { protected: int m; };
template <class S> class V : public P<V<S>> {
public:
  typedef P<V> Base;
  V(int) {}
protected:
  using Base::m;
};
struct W { template <class T> W(const T&) {} };
int f(double s = 1, const W& a = V<double>(1)) { return 0; }
int main() { return f(); }
