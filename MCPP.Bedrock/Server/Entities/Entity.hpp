// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    class Entity
    {
    public:
        explicit Entity(std::uintptr_t address);

        static Hooks::ServerFunction GetIDFunction();
        static Hooks::ServerFunction GetNameTagFunction();

        std::uintptr_t GetAddress() const;
        API::Bridge::Handle GetID() const;
        std::string_view GetTypeID() const;
        std::string_view GetNameTag() const;

    private:
        std::uintptr_t m_address = 0;
    };
}