#pragma once

#include <string>

// Every line up to a newline, and whatever follows the last one, as
// std::getline() splits a stream. Stops early once parse_line returns false.
template <class ParseLine>
inline void ForEachIniLine(const std::wstring &text, ParseLine parse_line)
{
	size_t start = 0, end;

	while (start < text.size()) {
		end = text.find(L'\n', start);
		if (end == std::wstring::npos)
			end = text.size();
		if (!parse_line(text.data() + start, end - start))
			return;
		start = end + 1;
	}
}
