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

  const auto commands{app.getRest()};
  if (commands.size() > 1) {
    std::println(std::cerr, "[error] trailing commands:");

    for (uint i = 1; i < commands.size(); i++)
      std::println(std::cerr, "  > {}", commands[i]);

    return 2;
  }

  auto printFormat{AsciiPrintFormat::Dec};
  std::string printFormatName{"decimal"};
  uint cellSize{8};

  for (const auto &command : commands)
    if (command == "bin") {
      printFormat = AsciiPrintFormat::Bin;
      printFormatName = "binary";
      cellSize = 12;
    } else if (command == "dec") {
      // default
    } else if (command == "hex") {
      printFormat = AsciiPrintFormat::Hex;
      printFormatName = "hexadecimal";
      cellSize = 7;
    } else if (command == "oct") {
      printFormat = AsciiPrintFormat::Oct;
      printFormatName = "octal";
      cellSize = 8;
    } else {
      std::println(std::cerr, "[error] invalid command: {}", command);
      return 2;
    }

  /* print table */
  const uint cols{4};
  const std::string hr{
      std::format("{}", std::string(cellSize * cols + cols + 1, '-'))};

  // header
  const std::string header{std::format("ASCII Table ({})", printFormatName)};

  std::println("{}", hr);
  std::println("| {}{}|", header,
               std::string(hr.size() - header.size() - 3, ' '));
  std::println("{}", hr);

  // body
  for (uint i = 33; i < 128; i++) {
    std::print("| ");

    switch (printFormat) {
    case AsciiPrintFormat::Bin:
      std::print("{:7b}", i);
      break;
    case AsciiPrintFormat::Dec:
      std::print("{:3d}", i);
      break;
    case AsciiPrintFormat::Hex:
      std::print("{:2x}", i);
      break;
    case AsciiPrintFormat::Oct:
      std::print("{:3o}", i);
      break;
    default:
      std::unreachable();
    }

    std::print(": {:c} ", i);

    if (i % cols == 0)
      std::println("|");
  }

  // filling and footer
  std::println(" |{}|", std::string(cellSize, ' '));
  std::println("{}", hr);

  return 0;
}
