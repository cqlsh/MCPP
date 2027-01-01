// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Plugins/PluginManager.hpp"

#include <algorithm>
#include <filesystem>
#include <format>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "MCPP.API/Bridge/Connection.hpp"
#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"
#include "MCPP.API/Bridge/Text.hpp"
#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Plugins/PluginFile.hpp"
#include "MCPP.Runtime/Plugins/PluginLibrary.hpp"

namespace MCPP::Bedrock::Plugins
{
    namespace
    {
        using API::Logging::Logger;

        struct Plugin
        {
            Runtime::Plugins::PluginLibrary library;
            const API::Bridge::Plugins::PluginEntry* entry = nullptr;
        };

        std::vector<Plugin>& GetPlugins()
        {
            static auto* const Loaded = new std::vector<Plugin>;

            return *Loaded;
        }

        std::string_view Read(API::Bridge::Text text)
        {
            return {text.data, text.size};
        }

        std::vector<std::filesystem::path> FindFiles()
        {
            using std::filesystem::directory_iterator;

            std::error_code error;
            std::vector<std::filesystem::path> files;
            const std::filesystem::path folder = std::filesystem::current_path(error) / "plugins";

            std::filesystem::create_directory(folder, error);

            for (directory_iterator file{folder, error}; file != directory_iterator{}; file.increment(error))
            {
                std::error_code fileError;

                if (PluginFile::IsLibrary(file->path()) && file->is_regular_file(fileError))
                {
                    files.push_back(file->path());
                }
            }

            if (error)
            {
                Logger::Severe(std::format("The plugins folder could not be read: error {}.", error.value()));
            }

            std::ranges::sort(files);

            return files;
        }

        void Load(const std::filesystem::path& path)
        {
            const std::string file = PluginFile::GetName(path);
            Plugin plugin;

            if (!plugin.library.Open(path))
            {
                Logger::Severe(std::format("{} could not be loaded: {}.", file, PluginFile::GetLoadError()));
                return;
            }

            plugin.entry = plugin.library.FindEntry();

            if (plugin.entry == nullptr)
            {
                Logger::Warning(std::format("{} is not a plugin.", file));
                return;
            }

            if (plugin.entry->bridgeVersion != API::Bridge::Plugins::PluginEntry::BridgeVersion)
            {
                Logger::Severe(std::format("{} was built for another version of MC++.", file));
                return;
            }

            const std::string_view name = Read(plugin.entry->name);
            const auto hasSameName = [name](const Plugin& other) { return Read(other.entry->name) == name; };

            if (std::ranges::any_of(GetPlugins(), hasSameName))
            {
                Logger::Severe(std::format("{} is skipped, {} is already loaded.", file, name));
                return;
            }

            GetPlugins().push_back(std::move(plugin));
        }
    }

    void PluginManager::EnableAll()
    {
        std::ranges::for_each(FindFiles(), &Load);

        API::Bridge::Handle handle;

        for (const Plugin& plugin : GetPlugins())
        {
            ++handle.value;

            Logger::Info(std::format("Enabling {} {}.", Read(plugin.entry->name), Read(plugin.entry->version)));
            plugin.entry->calls.enable(API::Bridge::Connection::server, handle);
        }
    }

    void PluginManager::DisableAll()
    {
        for (const Plugin& plugin : std::views::reverse(GetPlugins()))
        {
            Logger::Info(std::format("Disabling {} {}.", Read(plugin.entry->name), Read(plugin.entry->version)));
            plugin.entry->calls.disable();
        }
    }

    std::string_view PluginManager::GetName(API::Bridge::Handle plugin)
    {
        const std::vector<Plugin>& plugins = GetPlugins();

        if (plugin.value == 0 || plugin.value > plugins.size())
        {
            return "MC++";
        }

        return Read(plugins[plugin.value - 1].entry->name);
    }
}