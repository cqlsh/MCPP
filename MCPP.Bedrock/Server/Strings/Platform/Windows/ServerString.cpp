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
        constexpr std::size_t InnerCapacity = 15;

        struct Layout
        {
            const char* text = nullptr;
            std::uintptr_t unused = 0;
            std::size_t size = 0;
            std::size_t capacity = 0;
        };
    }

    std::string_view ServerString::Read(std::uintptr_t address)
    {
        const char* const inner = std::bit_cast<const char*>(address);
        Layout layout;
        std::memcpy(&layout, inner, sizeof(layout));

        return {layout.capacity > InnerCapacity ? layout.text : inner, layout.size};
    }
}