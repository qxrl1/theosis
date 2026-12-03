#include "logger.hpp"

namespace theosis
{
	void Logger::init(const std::string_view name)
	{
		if (AllocConsole())
		{
			SetConsoleTitleA(name.data());

			freopen_s(reinterpret_cast<FILE**>(stdout), "CONOUT$", "w", stdout);
		}
	}

	void Logger::kill()
	{
		if (FreeConsole())
		{
			fclose(stdout);
		}
	}

	std::unique_ptr<Logger> g_logger = std::make_unique<Logger>();
}
