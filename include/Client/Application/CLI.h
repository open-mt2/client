#pragma once

#include <Neoeter/Platform/Platform.h>

#include <string>

namespace OMT2Client::Application
{
	/**
	 * @brief Command line helper class.
	 */
	class CLI
	{
		public:
			enum class Result
			{
				Continue,
				ExitSuccess,
				InvalidArguments,
			};

			explicit CLI(const std::string& commandLine);
			~CLI();

			CLI(const CLI&) = delete;
			CLI& operator=(const CLI&) = delete;

			Result Process();

			const std::string& PythonCommandLine() const;
			bool PauseBeforeScript() const;

		private:
			std::string NormalizePythonCommandLine() const;

			std::string m_commandLine;
			std::string m_pythonCommandLine;
			PCHAR* m_argv;
			int m_count;
			bool m_pauseBeforeScript;
	};

	/**
	 * @brief Parses argv-style command line to std::string
	 *
	 * Joins the arguments into a single string and return the
	 * string result.
	 *
	 * @param argc Number of entries in @p argv including the program name.
	 * @param argv Null-terminated argument vector.
	 * @return string concat result.
	 */
	std::string ParseArgcArgv(int argc, char** argv);
}
