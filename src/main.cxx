#include <print>
#include <utility>

#include "libargs/app.hxx"

enum class AsciiPrintFormat { Bin, Dec, Hex, Oct };

auto main(int argc, char **argv) -> int {
  libargs::App app{"ascii", "1.0.0", "ascii table utility",
                   "ascii [-v | --version] [-h | --help] <command>",
                   "ascii is an utility to show the table of ASCII characters "
                   "and the corresponding numerical values"};

  if (const auto res{app.parse(argc, argv)}; !res) {
    std::println(std::cerr, "parse error: {}", res.error());
    return 2;
  };

  for (const auto &flag : app.getFlags()) {
    if (!flag.active)
      continue;

    switch (flag.shortName) {
    case 'v':
      std::println("{} version {}", app.getName(), app.getVersion());
      return 0;
    case 'h':
      app.printUsage();
      std::println();
      return 0;
    default:
      std::unreachable();
    }
  }

  auto printFormat{AsciiPrintFormat::Dec};
  const auto commands{app.getRest()};

  if (commands.size() > 1) {
    std::println(std::cerr, "[error] trailing commands:");

    for (uint i = 1; i < commands.size(); i++)
      std::println(std::cerr, "  > {}", commands[i]);

    return 2;
  }

  for (const auto &command : commands)
    if (command == "bin")
      printFormat = AsciiPrintFormat::Bin;
    else if (command == "dec")
      printFormat = AsciiPrintFormat::Dec;
    else if (command == "hex")
      printFormat = AsciiPrintFormat::Hex;
    else if (command == "oct")
      printFormat = AsciiPrintFormat::Oct;
    else {
      std::println(std::cerr, "[error] invalid command: {}", command);
      return 2;
    }

  return 0;
}
