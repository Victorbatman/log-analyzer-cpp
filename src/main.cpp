#include "LogAnalyzer.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

namespace {

struct CommandLineOptions {
    std::string inputPath;
    std::string outputPath = "report.txt";
    std::optional<std::string> keyword;
};

void printUsage(const char* programName, std::ostream& os) {
    os << "用法: " << programName
       << " -input <日志文件路径> [-output <报告输出路径>] [-keyword <关键字>]\n"
       << "参数:\n"
       << "  -input   指定要分析的日志文件路径，必填\n"
       << "  -output  指定分析报告输出路径，默认 report.txt\n"
       << "  -keyword 指定日志关键字过滤条件，可选，不区分大小写\n";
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
        } else if (arg == "-h" || arg == "--help") {
            printUsage(argv[0], std::cout);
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

void writeReport(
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

} // namespace

int main(int argc, char* argv[]) {
    try {
        const CommandLineOptions options = parseArguments(argc, argv);
        const LogAnalyzer analyzer;
        const LogAnalysisResult result = analyzer.analyze(options.inputPath, options.keyword);

        writeReport(result, options.keyword, std::cout);

        std::ofstream output(options.outputPath);
        if (!output.is_open()) {
            std::cerr << "错误: 无法创建报告文件: " << options.outputPath << '\n';
            return 1;
        }

        writeReport(result, options.keyword, output);
        if (!output.good()) {
            std::cerr << "错误: 写入报告文件失败: " << options.outputPath << '\n';
            return 1;
        }

        std::cout << "\n报告已写入: " << options.outputPath << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << "\n\n";
        printUsage(argv[0], std::cerr);
        return 1;
    }
}
