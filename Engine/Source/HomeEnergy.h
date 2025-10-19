#pragma once

// General Headers
#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <filesystem>
#include <string>
#include <sstream>
#include <array>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include <map>
#include <optional>
#include <set>
#define NOMINMAX
#include <cstdint>
#include <cstddef>
#include <limits>
#include <fstream>
#include <chrono>

#include <Windows.h>

// Home Energy core headers
#include "Engine/Core/Application.h"
#include "Engine/Core/Core.h"
#include "Engine/Core/Debug.h"
#include "Engine/Core/Input.h"

#define HENG_BIND_EVENT_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }