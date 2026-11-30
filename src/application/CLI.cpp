#include <Client/Application/CLI.h>
#include <Client/Application/Version.h>
#include <Neoeter/Platform/Base/Utils.h>
#include <Neoeter/Render/Util.h>

#include <vector>

namespace OMT2Client::Application
{
	CLI::CLI(const std::string& commandLine) : m_commandLine(commandLine), m_pythonCommandLine(NormalizePythonCommandLine()), m_argv(nullptr), m_count(0), m_pauseBeforeScript(false)
	{
		m_argv = CommandLineToArgv(m_commandLine.empty() ? const_cast<PCHAR>("") : &m_commandLine[0], &m_count);

		std::vector<std::string> tokens;
		SplitLine(m_commandLine.c_str(), " ", &tokens);
		m_pauseBeforeScript = !tokens.empty() && tokens[0] == "--pause-before-create-window";
	}

	CLI::~CLI()
	{
		SAFE_FREE_GLOBAL(m_argv);
	}

	CLI::Result CLI::Process()
	{
		bool quit = false;

		for (int i = 0; i < m_count; ++i)
		{
			const char* argument = m_argv[i];
			if (argument == nullptr)
				continue;
		}

		return quit ? Result::ExitSuccess : Result::Continue;
	}

	const std::string& CLI::PythonCommandLine() const
	{
		return m_pythonCommandLine;
	}

	bool CLI::PauseBeforeScript() const
	{
		return m_pauseBeforeScript;
	}

	std::string CLI::NormalizePythonCommandLine() const
	{
		const char* loginMark = "-cs";
		const char* plainLoginMark = "-ncs";
		const char* separator = " ";
		const int encodedArgumentCount = 3;

		std::vector<std::string> tokens;
		SplitLine(m_commandLine.c_str(), separator, &tokens);

		if (static_cast<int>(tokens.size()) == encodedArgumentCount && tokens[0] == loginMark)
		{
			char buffer[MAX_PATH];
			base64_decode(tokens[2].c_str(), buffer);
			tokens[2] = buffer;

			std::string result;
			string_join(separator, tokens, &result);
			return result;
		}

		if (static_cast<int>(tokens.size()) >= encodedArgumentCount && tokens[0] == plainLoginMark)
		{
			tokens[0] = loginMark;

			std::string result;
			string_join(separator, tokens, &result);
			return result;
		}

		return m_commandLine;
	}

	std::string ParseArgcArgv(int argc, char** argv)
	{
		std::string command;
		for (int i = 1; i < argc; ++i)
		{
			if (i > 1)
				command += ' ';

			command += argv[i];
		}

		return command;
	}
}
