#include "LogAnalyzer.h"

#include <cerrno>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

enum class ReportFormat {
    Text,
    Json,
};

struct CommandLineOptions {
    std::string inputPath;
    std::string outputPath = "report.txt";
    std::optional<std::string> keyword;
    ReportFormat format = ReportFormat::Text;
};

ReportFormat parseReportFormat(const std::string& value) {
    if (value == "text") {
        return ReportFormat::Text;
    }

    if (value == "json") {
        return ReportFormat::Json;
    }

    throw std::invalid_argument("无效的 -format 参数值: " + value + "，可选值为 text 或 json");
}

void printHelp(const char* programName, std::ostream& os) {
    os << "log-analyzer-cpp\n"
       << "一个用于统计日志级别、关键字过滤并生成文本或 JSON 报告的命令行工具。\n\n"
       << "用法:\n"
       << "  " << programName
       << " -input <日志文件路径> [-output <报告输出路径>] [-keyword <关键字>] [-format <text|json>]\n\n"
       << "参数说明:\n"
       << "  -input   指定要分析的日志文件路径，必填\n"
       << "  -output  指定分析报告输出路径，默认 report.txt\n"
       << "  -keyword 指定日志关键字过滤条件，可选，不区分大小写\n"
       << "  -format  指定报告格式，可选 text 或 json，默认 text\n"
       << "  -h, --help  显示帮助信息\n\n"
       << "使用示例:\n"
       << "  " << programName << " -input sample.log\n"
       << "  " << programName << " -input sample.log -output report.txt\n"
       << "  " << programName << " -input sample.log -keyword database\n"
       << "  " << programName << " -input sample.log -output report.json -format json\n";
}

std::string buildFileErrorMessage(const std::string& action, const std::string& path) {
    std::string message = action + ": " + path;
    if (errno != 0) {
        message += "，原因: ";
        message += std::strerror(errno);
    }
    return message;
}

CommandLineOptions parseArguments(int argc, char* argv[]) {
    CommandLineOptions options;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-input") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("缺少 -input 参数值");
            }
            options.inputPath = argv[++i];
        } else if (arg == "-output") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("缺少 -output 参数值");
            }
            options.outputPath = argv[++i];
        } else if (arg == "-keyword") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("缺少 -keyword 参数值");
            }
            options.keyword = argv[++i];
        } else if (arg == "-format") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("缺少 -format 参数值");
            }
            options.format = parseReportFormat(argv[++i]);
        } else if (arg == "-h" || arg == "--help") {
            printHelp(argv[0], std::cout);
            std::exit(0);
        } else {
            throw std::invalid_argument("未知参数: " + arg);
        }
    }

    if (options.inputPath.empty()) {
        throw std::invalid_argument("缺少必填参数 -input");
    }

    return options;
}

std::string escapeJsonString(const std::string& value) {
    std::ostringstream escaped;

    for (unsigned char ch : value) {
        switch (ch) {
        case '\"':
            escaped << "\\\"";
            break;
        case '\\':
            escaped << "\\\\";
            break;
        case '\b':
            escaped << "\\b";
            break;
        case '\f':
            escaped << "\\f";
            break;
        case '\n':
            escaped << "\\n";
            break;
        case '\r':
            escaped << "\\r";
            break;
        case '\t':
            escaped << "\\t";
            break;
        default:
            if (ch < 0x20) {
                const char* hex = "0123456789ABCDEF";
                escaped << "\\u00" << hex[ch >> 4] << hex[ch & 0x0F];
            } else {
                escaped << static_cast<char>(ch);
            }
            break;
        }
    }

    return escaped.str();
}

void writeTextReport(
    const LogAnalysisResult& result,
    const std::optional<std::string>& keyword,
    std::ostream& os) {
    os << "日志分析报告\n"
       << "============\n"
       << "关键字过滤: " << (keyword ? *keyword : "未启用") << '\n'
       << "总行数: " << result.totalLines << '\n'
       << "空行数: " << result.emptyLines << '\n'
       << "ERROR 行数: " << result.errorLines << '\n'
       << "WARNING/WARN 行数: " << result.warningLines << '\n'
       << "INFO 行数: " << result.infoLines << '\n'
       << "\n前 5 条 ERROR 日志:\n";

    if (result.firstErrorLogs.empty()) {
        os << "(无)\n";
        return;
    }

    for (std::size_t i = 0; i < result.firstErrorLogs.size(); ++i) {
        os << i + 1 << ". " << result.firstErrorLogs[i] << '\n';
    }
}

void writeJsonReport(
    const LogAnalysisResult& result,
    const std::optional<std::string>& keyword,
    std::ostream& os) {
    os << "{\n"
       << "  \"total_lines\": " << result.totalLines << ",\n"
       << "  \"empty_lines\": " << result.emptyLines << ",\n"
       << "  \"error_lines\": " << result.errorLines << ",\n"
       << "  \"warning_lines\": " << result.warningLines << ",\n"
       << "  \"info_lines\": " << result.infoLines << ",\n"
       << "  \"keyword_filter\": ";

    if (keyword) {
        os << '\"' << escapeJsonString(*keyword) << '\"';
    } else {
        os << "null";
    }

    os << ",\n"
       << "  \"first_error_logs\": [";

    if (result.firstErrorLogs.empty()) {
        os << "]\n}\n";
        return;
    }

    os << '\n';
    for (std::size_t i = 0; i < result.firstErrorLogs.size(); ++i) {
        os << "    \"" << escapeJsonString(result.firstErrorLogs[i]) << '"';
        if (i + 1 < result.firstErrorLogs.size()) {
            os << ',';
        }
        os << '\n';
    }

    os << "  ]\n}\n";
}

void writeReport(
    const LogAnalysisResult& result,
    const std::optional<std::string>& keyword,
    ReportFormat format,
    std::ostream& os) {
    if (format == ReportFormat::Json) {
        writeJsonReport(result, keyword, os);
        return;
    }

    writeTextReport(result, keyword, os);
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const CommandLineOptions options = parseArguments(argc, argv);
        const LogAnalyzer analyzer;
        const LogAnalysisResult result = analyzer.analyze(options.inputPath, options.keyword);

        writeReport(result, options.keyword, options.format, std::cout);

        errno = 0;
        std::ofstream output(options.outputPath);
        if (!output.is_open()) {
            std::cerr << "错误: "
                      << buildFileErrorMessage("无法创建报告文件", options.outputPath)
                      << '\n';
            return 1;
        }

        writeReport(result, options.keyword, options.format, output);
        if (!output.good()) {
            std::cerr << "错误: 写入报告文件失败: " << options.outputPath << '\n';
            return 1;
        }

        std::ostream& statusStream =
            options.format == ReportFormat::Json ? std::cerr : std::cout;
        statusStream << "\n报告已写入: " << options.outputPath << '\n';
        return 0;
    } catch (const std::invalid_argument& ex) {
        std::cerr << "参数错误: " << ex.what() << "\n\n";
        printHelp(argv[0], std::cerr);
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << '\n';
        return 1;
    }
}
