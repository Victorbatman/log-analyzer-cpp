#include "LogAnalyzer.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

LogAnalysisResult LogAnalyzer::analyze(const std::string& inputPath) const {
    std::ifstream input(inputPath);
    if (!input.is_open()) {
        throw std::runtime_error("无法打开日志文件: " + inputPath);
    }

    LogAnalysisResult result;
    std::string line;

    while (std::getline(input, line)) {
        ++result.totalLines;

        if (isBlankLine(line)) {
            ++result.emptyLines;
        }

        if (line.find("ERROR") != std::string::npos) {
            ++result.errorLines;
            if (result.firstErrorLogs.size() < 5) {
                result.firstErrorLogs.push_back(line);
            }
        }

        if (line.find("WARNING") != std::string::npos ||
            line.find("WARN") != std::string::npos) {
            ++result.warningLines;
        }

        if (line.find("INFO") != std::string::npos) {
            ++result.infoLines;
        }
    }

    if (input.bad()) {
        throw std::runtime_error("读取日志文件时发生错误: " + inputPath);
    }

    return result;
}

bool LogAnalyzer::isBlankLine(const std::string& line) {
    return std::all_of(line.begin(), line.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
}
