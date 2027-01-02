#include "Formatters.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>

int64_t getCurrentTimestamp()
{
    return static_cast<int64_t>(std::time(nullptr));
}

std::string formatDate(int64_t timestamp)
{
    std::time_t time = static_cast<std::time_t>(timestamp);
    std::tm tm = geode::localtime(time);

    std::stringstream ss;
    ss << std::put_time(&tm, "%d/%m/%Y %H:%M");

    return ss.str();
}

std::string formatRelativeTime(int64_t timestamp)
{
    int64_t now = getCurrentTimestamp();
    int64_t diff = now - timestamp;

    if (diff < 60)
        return "Just now";

    if (diff < 3600)
    {
        int64_t minutes = diff / 60;
        return std::to_string(minutes) +
            (minutes == 1 ? " minute ago" : " minutes ago");
    }

    if (diff < 86400)
    {
        int64_t hours = diff / 3600;
        return std::to_string(hours) +
            (hours == 1 ? " hour ago" : " hours ago");
    }

    if (diff < 604800)
    {
        int64_t days = diff / 86400;
        return std::to_string(days) +
            (days == 1 ? " day ago" : " days ago");
    }

    return formatDate(timestamp);
}
