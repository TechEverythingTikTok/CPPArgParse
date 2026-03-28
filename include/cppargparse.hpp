#pragma once

#include <cstddef>
#include <string>

namespace cpp_arg_parse {

	// exposed data
	// -----------------------
	extern size_t min_args;
	extern std::string default_usage;
	extern std::string help_message;
	// -----------------------

	enum class ReturnType {
		Success,
		InvalidUsage,
		UnfinishedArgument,
		DisplayedHelp
	};

	namespace submit {
		void Boolean(
			const char* name,
			std::string description,
			bool* boolean
		);

		void String(
			const char* name,
			std::string description,
			char* src
		);

		void StringN(
			const char* name,
			std::string description,
			char* src,
			size_t len
		);

		void Integer(
			const char* name,
			std::string description,
			int* src
		);
	}

	namespace parse {
		void help();
		ReturnType args(int argc, const char* argv[]);
	}
}
