// Decodes hand-written bytes: id = 150, stamp.seconds = 7.
#include "msample.wolaz.hpp"

int main() {
  const char bytes[] = {0x08, static_cast<char>(0x96), 0x01, 0x12, 0x02, 0x08, 0x07};
  const auto sample = wolaz::decode<msample::decode::Sample>(bytes);
  if (!sample || sample->id.value_or(0) != 150) return 1;
  const auto stamp = sample->stamp.get();
  return stamp && stamp->seconds.value_or(0) == 7 ? 0 : 2;
}
