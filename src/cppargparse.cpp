#include "cppargparse.hpp"
#include <unordered_map>
#include <string>
#include <memory>
#include <cstddef>
#include <iostream>
#include <cstring>

namespace cpp_arg_parse {

	// exposed data
	// -----------------------
	size_t min_args = 0;
	std::string default_usage = "";
	std::string help_message = "";
	// -----------------------

	enum class ArgType {
		Boolean,
		String,
		StringN,
		Integer
	};

	struct Argument {
		std::string description;
		ArgType type;
		void* data;
		size_t n;
	};

	std::unordered_map<std::string, std::unique_ptr<Argument>> argmap;

	void strncpy_null_term(char* dest, const char* src, size_t n) {
    	if (n == 0) return;

    	size_t c = 0;

    	while (src[c] && c < n) {
        	dest[c] = src[c];
        	c++;
    	}

    	dest[c] = '\0';
	}

	namespace submit {
		void Boolean(
			const char* name,
			std::string description,
			bool* boolean
		) {
			auto arg = std::make_unique<Argument>();

			arg->description = description;
			arg->type = ArgType::Boolean;
			arg->data = boolean;

			argmap[name] = std::move(arg);
		}

		void String(
			const char* name,
			std::string description,
			char* src
		) {
			auto arg = std::make_unique<Argument>();

			arg->description = description;
			arg->type = ArgType::String;
			arg->data = src;

			argmap[name] = std::move(arg);
		}

		void StringN(
			const char* name,
			std::string description,
			char* src,
			size_t len
		) {
			auto arg = std::make_unique<Argument>();

			arg->description = description;
			arg->type = ArgType::StringN;
			arg->data = src;
			arg->n = len;

			argmap[name] = std::move(arg);
		}

		void Integer(
			const char* name,
			std::string description,
			int* src
		) {
			auto arg = std::make_unique<Argument>();

			arg->description = description;
			arg->type = ArgType::Integer;
			arg->data = src;

			argmap[name] = std::move(arg);
		}
	}

	ReturnType check_traverse(size_t& traverse, int argc, const char* argv[]) {
		traverse++;
		if (traverse >= argc) {
			traverse--;
			std::cerr << "Unfinished flag '" << argv[traverse] << "'" << std::endl;
			return ReturnType::UnfinishedArgument;
		}
		return ReturnType::Success;
	}

	namespace parse {
		void help() {
			help_message.clear();
			for (auto& it: argmap) {
				help_message += it.first + " : " + it.second->description + "\n";
			}
		}

		ReturnType args(int argc, const char* argv[]) {

			if (argc < min_args) {
				std::cerr << default_usage << std::endl;
				return ReturnType::InvalidUsage;
			}

			size_t traverse = 1;

			if (traverse >= argc) {
				std::cerr << default_usage << std::endl;
				return ReturnType::InvalidUsage;
			}

			while (traverse < argc) {
				if (std::string("--help") == argv[traverse]) {
					std::cout << help_message;
					return ReturnType::DisplayedHelp;
				}
				auto it = argmap.find(argv[traverse]);
				if (it != argmap.end()) {
					auto& arg = it->second;

					if (arg->type == ArgType::Boolean) {
						*(bool*)(arg->data) = true;

					} else if (arg->type == ArgType::String) {
						ReturnType t = check_traverse(traverse, argc, argv);
						if (t != ReturnType::Success) return t;

						strcpy((char*)(arg->data), argv[traverse]);

					} else if (arg->type == ArgType::StringN) {
						ReturnType t = check_traverse(traverse, argc, argv);
						if (t != ReturnType::Success) return t;

						strncpy_null_term((char*)(arg->data), argv[traverse], arg->n);

					} else if (arg->type == ArgType::Integer) {
						ReturnType t = check_traverse(traverse, argc, argv);
						if (t != ReturnType::Success) return t;

						int r = std::stoi(argv[traverse]);
						*(int*)(arg->data) = r;

					}
					traverse++;
				} else {
					traverse++;
				}
			}

			return ReturnType::Success;
		}
	}
}