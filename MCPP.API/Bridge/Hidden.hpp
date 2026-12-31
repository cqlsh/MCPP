// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#if __has_cpp_attribute(gnu::visibility)
#define MCPP_HIDDEN [[gnu::visibility("hidden")]]
#else
#define MCPP_HIDDEN
#endif