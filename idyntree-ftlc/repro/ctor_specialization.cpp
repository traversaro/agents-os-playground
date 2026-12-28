// Explicit specialization of a converting constructor template
enum Order { Row, Col };
template <Order o> struct M {
    int v;
    M(int i) : v(i) {}
    template <Order p> M(const M<p>& other);
};
template <> template <> M<Row>::M(const M<Col>& other) : v(other.v + 1) {}
int main() { M<Col> c(1); M<Row> r(c); return r.v - 2; }
