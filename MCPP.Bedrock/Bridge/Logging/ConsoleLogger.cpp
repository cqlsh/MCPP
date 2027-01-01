// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bridge/Logging/ConsoleLogger.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <format>
#include <string>
#include <string_view>
#include <tuple>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Logging/LoggerCalls.hpp"
#include "MCPP.API/Bridge/Text.hpp"
#include "MCPP.API/Logging/Level.hpp"
#include "MCPP.Bedrock/Bridge/Logging/LocalTime.hpp"
#include "MCPP.Bedrock/Plugins/PluginManager.hpp"

namespace MCPP::Bedrock::Bridge::Logging
{
    namespace
    {
        std::string_view GetLabel(API::Logging::Level level)
        {
            switch (level)
            {
                case API::Logging::Level::Warning:
                    return "WARN";
                case API::Logging::Level::Severe:
                    return "ERROR";
                default:
                    return "INFO";
            }
        }

        std::string MakePrintable(std::string_view text)
        {
            std::string printable{text};

            for (std::size_t index = 0; index < printable.size(); ++index)
            {
                const auto byte = static_cast<std::uint8_t>(printable[index]);

                if (byte < 0x20 || byte == 0x7F)
                {
                    printable[index] = ' ';
                }
                else if (byte >= 0x80 && byte < 0xA0 && index > 0 && printable[index - 1] == '\xC2')
                {
                    printable.replace(index - 1, 2, 2, ' ');
                }
            }

            return printable;
        }

        void Log(API::Bridge::Handle plugin, API::Logging::Level level, API::Bridge::Text message)
        {
            const LocalTime time = LocalTime::GetCurrent();
            const std::string text = std::format(
                "[{}] {}", Plugins::PluginManager::GetName(plugin), std::string_view{message.data, message.size}
            );
            const std::string line = std::format(
                "[{:04}-{:02}-{:02} {:02}:{:02}:{:02}:{:03} {}] {}\n", time.year, time.month, time.day,
                time.hour, time.minute, time.second, time.millisecond, GetLabel(level),
                MakePrintable(text)
            );

            std::ignore = std::fwrite(line.data(), 1, line.size(), stdout);
            std::ignore = std::fflush(stdout);
        }
    }

    API::Bridge::Logging::LoggerCalls ConsoleLogger::GetCalls()
    {
        return {.log = &Log};
    }
}