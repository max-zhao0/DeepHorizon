#pragma once

#include <string>
#include <vector>

namespace utils {
    std::vector<std::string> split(std::string in_string, char delimiter=' ') {
        std::vector<std::string> out;
        std::string curr = "";
        for (char c : in_string) {
            if (c == delimiter) {
                out.push_back(curr);
                curr = "";
            } else {
                curr.push_back(c);
            }
        }
        out.push_back(curr);
        return out;
    }
}