#include <iostream>
#include <stdexcept>

#include "argument_parser.hpp"

int main(int argc, char* argv[]) {
	try {
		Arguments args = parseArgs(argc, argv);
		std::cout << args.directory << " " << args.n << std::endl;
	} catch (const std::runtime_error& e) {
		std::cout << e.what() << std::endl;
	}
}