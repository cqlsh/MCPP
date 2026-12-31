// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Scanning
{
    class Scanner
    {
    public:
        static std::vector<std::optional<std::size_t>> Find(
            std::span<const std::uint8_t> code, std::span<const Pattern> patterns
        );
    };
}