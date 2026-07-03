#include "LogAnalyzer.h"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>

namespace {

std::string toUpper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    return value;
}

std::string buildFileErrorMessage(const std::string& action, const std::string& path) {
    std::string message = action + ": " + path;
    if (errno != 0) {
        message += "，原因: ";
        message += std::strerror(errno);
    }
    return message;
}

} // namespace

LogAnalysisResult LogAnalyzer::analyze(
    const std::string& inputPath,
    const std::optional<std::string>& keyword) const {
    errno = 0;
    std::ifstream input(inputPath);
    if (!input.is_open()) {
        throw std::runtime_error(buildFileErrorMessage("无法打开日志文件", inputPath));
    }

    LogAnalysisResult result;
    std::string line;
    const std::optional<std::string> normalizedKeyword =
        keyword ? std::make_optional(toUpper(*keyword)) : std::nullopt;

    while (std::getline(input, line)) {
        const std::string normalizedLine = toUpper(line);

        if (normalizedKeyword &&
            normalizedLine.find(*normalizedKeyword) == std::string::npos) {
            continue;
        }

        ++result.totalLines;

        if (isBlankLine(line)) {
            ++result.emptyLines;
        }

        if (normalizedLine.find("ERROR") != std::string::npos) {
            ++result.errorLines;
            if (result.firstErrorLogs.size() < 5) {
                result.firstErrorLogs.push_back(line);
            }
        }

        if (normalizedLine.find("WARNING") != std::string::npos ||
            normalizedLine.find("WARN") != std::string::npos) {
            ++result.warningLines;
        }

        if (normalizedLine.find("INFO") != std::string::npos) {
            ++result.infoLines;
        }
    }

    if (input.bad()) {
        throw std::runtime_error(buildFileErrorMessage("读取日志文件时发生错误", inputPath));
    }

    return result;
}

bool LogAnalyzer::isBlankLine(const std::string& line) {
    return std::all_of(line.begin(), line.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
}
