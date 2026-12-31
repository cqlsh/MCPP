// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#if __has_cpp_attribute(gnu::dllexport)
#define MCPP_EXPORT [[gnu::dllexport]]
#elif __has_cpp_attribute(gnu::visibility)
#define MCPP_EXPORT [[gnu::visibility("default")]]
#else
#define MCPP_EXPORT __declspec(dllexport)
#endif