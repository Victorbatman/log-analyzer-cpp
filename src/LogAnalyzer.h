#ifndef LOG_ANALYZER_H
#define LOG_ANALYZER_H

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

struct LogAnalysisResult {
    std::size_t totalLines = 0;
    std::size_t emptyLines = 0;
    std::size_t errorLines = 0;
    std::size_t warningLines = 0;
    std::size_t infoLines = 0;
    std::vector<std::string> firstErrorLogs;
};

class LogAnalyzer {
public:
    LogAnalysisResult analyze(
        const std::string& inputPath,
        const std::optional<std::string>& keyword = std::nullopt) const;

private:
    static bool isBlankLine(const std::string& line);
};

#endif
