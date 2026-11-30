/**
 * @file Application.h
 * @brief Declares the client application entry object.
 */

#pragma once

#include "Client/Application/CLI.h"
#include <Client/Application/Context.h>
#include <Client/Python/Application/PythonApplication.h>

#include <memory>
#include <string>

namespace OMT2Client::Application
{
	/**
	 * @brief OpenMT2 Client entry point.
	 *
	 * Application connects the platform context, the Python runtime and the game
	 * session. It performs process-wide setup, parses the command line and runs a
	 * single GameSession. One instance lives for the whole process; copying is
	 * disabled so the owned runtimes have a single owner.
	 */
	class Application
	{
		public:
			Application();
			~Application();
			Application(const Application&) = delete;
			Application& operator=(const Application&) = delete;

			/**
			 * @brief Runs the client from an argv-style command line.
			 *
			 * Joins the arguments into a single string and forwards to the
			 * string overload.
			 *
			 * @param argc Number of entries in @p argv including the program name.
			 * @param argv Null-terminated argument vector.
			 * @return Process exit code: 0 on success, non-zero on failure.
			 */
			int Run(int argc, char** argv);

			/**
			 * @brief Runs the client from a single joined command line.
			 *
			 * Initialises the process, parses @p commandLine runs the game
			 * session and shuts the process down. A non-empty context error is
			 * shown to the user after shutdown.
			 *
			 * @param commandLine Arguments without the program name.
			 * @return Process exit code: 0 on success, non-zero on failure.
			 */
			int Run(const std::string& commandLine);

		private:
			/**
			 * @brief Applies process-wide setup before the game session starts.
			 *
			 * Enables debug heap checks, installs the locale code page and opens
			 * the console and log output.
			 */
			void Initialize();

			/**
			 * @brief Creates the Python runtime and runs one game session.
			 *
			 * Creates the startup window and loading screen, verifies the Python
			 * standard library and hands control to GameSession. The Python
			 * runtime is released on every return path.
			 *
			 * @param arguments Parsed command line forwarded to the session.
			 * @return Process exit code for the session.
			 */
			int RunGame(const CLI& arguments);

			/// Releases the game data source and destroys the Python runtime.
			void Shutdown();

			Context context;
			std::unique_ptr<CPythonApplication> pythonApplication;
	};
}
