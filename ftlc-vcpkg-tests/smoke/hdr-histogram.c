#include <hdr/hdr_histogram.h>
#include "check.h"
int main(void) { struct hdr_histogram* h; CHECK(!hdr_init(1, 3600000000LL, 3, &h)); for (int i = 1; i <= 100000; i++) hdr_record_value(h, i); printf("%lld %lld %.1f\n", (long long)hdr_value_at_percentile(h, 50), (long long)hdr_value_at_percentile(h, 99.9), hdr_mean(h)); CHECK(h->total_count == 100000 && hdr_value_at_percentile(h, 50) >= 49950 && hdr_value_at_percentile(h, 50) <= 50050); }
