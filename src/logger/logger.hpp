#pragma once
#include "common.hpp"
#include <array>

namespace theosis 
{
	enum class LogColor : uint32_t
	{
		RESET,
		BLUE
	};
	
	enum class LogLevel : uint32_t 
	{
		INFO,
		DEBUG,
		WARN,
		FATAL,
	};
	
	class Logger final 
	{
	public:

		void init(const std::string_view name);
		void kill();

		template <typename... Args>
		void print(LogLevel level, const std::string_view fmt, Args&&... args)
		{
			constexpr std::array<const char*, 4> levels{ "info", "debug", "warn", "fatal" };

			std::cout << '[' << levels[static_cast<uint32_t>(level)] << ']' << " [theosis]: " << std::vformat(fmt, std::make_format_args(args...)).c_str() << '\n';
		}

	private:
	};

	extern std::unique_ptr<Logger> g_logger;
}

#define LOG_INFO(fmt, ...) theosis::g_logger->print(theosis::LogLevel::INFO, fmt, ##__VA_ARGS__)
#define LOG_DEBUG(fmt, ...) theosis::g_logger->print(theosis::LogLevel::DEBUG, fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...) theosis::g_logger->print(theosis::LogLevel::WARN, fmt, ##__VA_ARGS__)
#define LOG_FATAL(fmt, ...) theosis::g_logger->print(theosis::LogLevel::FATAL, fmt, ##__VA_ARGS__)
