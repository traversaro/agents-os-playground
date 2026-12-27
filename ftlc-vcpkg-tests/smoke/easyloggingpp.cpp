#include <easylogging++.h>
#include <fstream>
#include "check.h"
#undef CHECK
#define CHECK(x) do { if (!(x)) { printf("failed %d\n", __LINE__); return 1; } } while (0)
INITIALIZE_EASYLOGGINGPP
int main() { remove("e.log"); el::Configurations c; c.setToDefault(); c.setGlobally(el::ConfigurationType::Format, "%level %msg"); c.setGlobally(el::ConfigurationType::Filename, "e.log"); c.setGlobally(el::ConfigurationType::ToStandardOutput, "false"); el::Loggers::reconfigureLogger("default", c); LOG(INFO) << "hi " << 5; LOG(WARNING) << "w"; LOG_IF(false, ERROR) << "no"; el::Loggers::flushAll(); std::ifstream f("e.log"); std::string l; int n = 0; while (std::getline(f, l)) { puts(l.c_str()); n++; } CHECK(n == 2); }
