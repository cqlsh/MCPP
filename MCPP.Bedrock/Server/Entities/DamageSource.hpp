// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    class DamageSource
    {
    public:
        explicit DamageSource(std::uintptr_t address);

        std::string_view GetCause() const;
        API::Bridge::Handle GetDamagingEntityID() const;
        API::Bridge::Handle GetDamagingProjectileID() const;

    private:
        std::uintptr_t m_address = 0;
    };
}