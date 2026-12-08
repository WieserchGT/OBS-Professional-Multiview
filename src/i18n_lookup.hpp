// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <string_view>

inline std::string_view resolve_locale_text(std::string_view key, std::string_view localized,
					    std::string_view spanish_fallback) noexcept
{
	if (localized != key)
		return localized;
	return spanish_fallback.empty() ? key : spanish_fallback;
}
