// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Plugins/PluginFile.hpp"

#include <cstddef>
#include <filesystem>
#include <format>
#include <string>
#include <tuple>

#include <Windows.h>

namespace MCPP::Bedrock::Plugins
{
    bool PluginFile::IsLibrary(const std::filesystem::path& path)
    {
        return CompareStringOrdinal(path.extension().c_str(), -1, L".dll", -1, TRUE) == CSTR_EQUAL;
    }

    std::string PluginFile::GetName(const std::filesystem::path& path)
    {
        const std::wstring name = path.filename().wstring();
        const auto length = static_cast<int>(name.size());
        const int size = WideCharToMultiByte(CP_UTF8, 0, name.data(), length, nullptr, 0, nullptr, nullptr);
        std::string text(static_cast<std::size_t>(size), '\0');

        std::ignore = WideCharToMultiByte(CP_UTF8, 0, name.data(), length, text.data(), size, nullptr, nullptr);

        return text;
    }

    std::string PluginFile::GetLoadError()
    {
        const DWORD error = GetLastError();

        switch (error)
        {
        case ERROR_BAD_EXE_FORMAT:
            return "it is not a 64-bit library";
        case ERROR_MOD_NOT_FOUND:
            return "a library it needs is missing";
        case ERROR_PROC_NOT_FOUND:
            return "a library it needs is too old or too new";
        default:
            return std::format("error {}", error);
        }
    }
}