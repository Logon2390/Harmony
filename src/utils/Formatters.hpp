#pragma once
#include <cstdint>
#include <string>

int64_t getCurrentTimestamp();
std::string formatDate(int64_t timestamp);
std::string formatRelativeTime(int64_t timestamp);
