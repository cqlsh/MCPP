// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace MCPP::Bedrock::Server::Scanning
{
    struct Anchor
    {
        std::size_t offset = 0;
        std::uint8_t value = 0;
    };

    struct Anchors
    {
        Anchor rarest;
        Anchor second;
    };

    class AnchorSearch
    {
    public:
        static std::size_t FindNext(
            std::span<const std::uint8_t> code, std::size_t start, std::size_t end, const Anchors& anchors
        );
    };
}