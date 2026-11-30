#include <Client/Application/Context.h>
#include <Neoeter/Platform/Port.h>

#ifdef _DEBUG
#include <crtdbg.h>
#endif

bool __IS_TEST_SERVER_MODE__ = false;

namespace OMT2Client::Application
{
	char error_string[512] = "";

	Context::Context() : instance(Neoeter::Platform::ModuleHandle())
	{
	}

	Context::~Context() = default;

	PlatformInstance Context::Instance() const
	{
		return instance;
	}

	bool Context::IsDebug()
	{
#ifdef _DEBUG
		return true;
#else
		return false;
#endif
	}

	bool Context::IsLinux()
	{
		return Neoeter::Platform::IsLinux();
	}

	bool Context::IsDistribute()
	{
#ifdef _DISTRIBUTE
		return true;
#else
		return false;
#endif
	}

	bool Context::IsTestServer()
	{
		return __IS_TEST_SERVER_MODE__;
	}

	void Context::SetTestServer(bool enabled)
	{
		__IS_TEST_SERVER_MODE__ = enabled;
	}

	void Context::EnableDebugHeapChecks()
	{
#ifdef _DEBUG
		_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_CHECK_CRT_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
	}

	const char* Context::ClientVersion()
	{
#ifdef OPENMT2_CLIENT_VERSION
		return OPENMT2_CLIENT_VERSION;
#else
		return "unknown";
#endif
	}

	int Context::CompilerVersion()
	{
		return Neoeter::Platform::CompilerVersion();
	}

	void Context::SetErrorString(const char* error)
	{
		if (error == nullptr)
		{
			error_string[0] = '\0';
			return;
		}

		strncpy(error_string, error, sizeof(error_string) - 1);
		error_string[sizeof(error_string) - 1] = '\0';
	}

	const char* Context::ErrorString()
	{
		return error_string;
	}
}
