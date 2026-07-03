# log-analyzer-cpp

`log-analyzer-cpp` 是一个使用 C++17 编写的命令行日志分析工具，用于读取日志文件并生成基础统计报告。

## 功能

- 统计日志总行数
- 统计空行数
- 统计包含 `ERROR` 的行数，日志级别匹配不区分大小写
- 统计包含 `WARNING` 或 `WARN` 的行数，日志级别匹配不区分大小写
- 统计包含 `INFO` 的行数，日志级别匹配不区分大小写
- 支持使用 `-keyword` 按关键字过滤日志行，关键字匹配不区分大小写
- 支持使用 `-format` 选择文本或 JSON 报告格式
- 支持 `-h` 和 `--help` 输出完整帮助信息
- 收集并输出前 5 条 `ERROR` 日志内容
- 将分析结果同时输出到终端和报告文件
- 处理文件不存在、参数缺失、未知参数、报告文件写入失败等错误

## 项目结构

```text
log-analyzer-cpp/
├── CMakeLists.txt
├── README.md
├── sample.log
└── src/
    ├── main.cpp
    ├── LogAnalyzer.h
    └── LogAnalyzer.cpp
```

## 编译方式

```bash
cmake -S . -B build
cmake --build build
```

## 运行示例

使用默认报告输出路径 `report.txt`：

```bash
./build/log-analyzer-cpp -input sample.log
```

指定报告输出路径：

```bash
./build/log-analyzer-cpp -input sample.log -output report.txt
```

按关键字过滤，仅分析包含 `database` 的日志行：

```bash
./build/log-analyzer-cpp -input sample.log -output report.txt -keyword database
```

输出 JSON 格式报告：

```bash
./build/log-analyzer-cpp -input sample.log -output report.json -format json
```

查看帮助：

```bash
./build/log-analyzer-cpp --help
```

帮助信息示例：

```text
log-analyzer-cpp
一个用于统计日志级别、关键字过滤并生成文本或 JSON 报告的命令行工具。

用法:
  ./build/log-analyzer-cpp -input <日志文件路径> [-output <报告输出路径>] [-keyword <关键字>] [-format <text|json>]

参数说明:
  -input   指定要分析的日志文件路径，必填
  -output  指定分析报告输出路径，默认 report.txt
  -keyword 指定日志关键字过滤条件，可选，不区分大小写
  -format  指定报告格式，可选 text 或 json，默认 text
  -h, --help  显示帮助信息

使用示例:
  ./build/log-analyzer-cpp -input sample.log
  ./build/log-analyzer-cpp -input sample.log -output report.txt
  ./build/log-analyzer-cpp -input sample.log -keyword database
  ./build/log-analyzer-cpp -input sample.log -output report.json -format json
```

## 参数说明

| 参数 | 是否必填 | 默认值 | 说明 |
| --- | --- | --- | --- |
| `-input` | 是 | 无 | 指定要分析的日志文件路径 |
| `-output` | 否 | `report.txt` | 指定分析报告输出路径 |
| `-keyword` | 否 | 未启用 | 指定日志关键字过滤条件，仅分析包含该关键字的日志行，匹配不区分大小写 |
| `-format` | 否 | `text` | 指定报告格式，可选 `text` 或 `json` |
| `-h`, `--help` | 否 | 无 | 输出工具简介、参数说明和使用示例 |

## 输出示例

文本报告：

```text
日志分析报告
============
关键字过滤: 未启用
总行数: 14
空行数: 1
ERROR 行数: 6
WARNING/WARN 行数: 3
INFO 行数: 4

前 5 条 ERROR 日志:
1. 2026-07-03 09:00:04 Error Failed to connect to database
2. 2026-07-03 09:00:06 error Database timeout after retry
3. 2026-07-03 09:00:08 ERROR Could not write audit event
4. 2026-07-03 09:00:10 ERROR Worker thread crashed
5. 2026-07-03 09:00:11 ERROR Restarting worker thread failed
```

JSON 报告：

```json
{
  "total_lines": 14,
  "empty_lines": 1,
  "error_lines": 6,
  "warning_lines": 3,
  "info_lines": 4,
  "keyword_filter": null,
  "first_error_logs": [
    "2026-07-03 09:00:04 Error Failed to connect to database",
    "2026-07-03 09:00:06 error Database timeout after retry",
    "2026-07-03 09:00:08 ERROR Could not write audit event",
    "2026-07-03 09:00:10 ERROR Worker thread crashed",
    "2026-07-03 09:00:11 ERROR Restarting worker thread failed"
  ]
}
```
