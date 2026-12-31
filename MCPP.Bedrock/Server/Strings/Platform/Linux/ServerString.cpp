// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>

namespace MCPP::Bedrock::Server::Strings
{
    namespace
    {
        struct Layout
        {
            std::size_t capacity = 0;
            std::size_t size = 0;
            const char* text = nullptr;
        };
    }

    std::string_view ServerString::Read(std::uintptr_t address)
    {
        const char* const inner = std::bit_cast<const char*>(address);
        Layout layout;
        std::memcpy(&layout, inner, sizeof(layout));

        if ((layout.capacity & 1) != 0)
        {
            return {layout.text, layout.size};
        }

        return {inner + 1, (layout.capacity & 0xFF) / 2};
    }
}