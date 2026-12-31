#include <iostream>
#include <stdexcept>

#include "argument_parser.hpp"
#include "directory_scanner.hpp"

int main(int argc, char* argv[]) {
	try {
		Arguments args = parseArgs(argc, argv);
		FileList files = scanDirectory(args.directory);

		for (const auto& entry : files) {
			std::cout << entry << '\n';
		}
	} catch (const std::runtime_error& e) {
		std::cout << e.what() << std::endl;
	}
}