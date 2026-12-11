// Check the INI line splitter against the standard stream on already-decoded text.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../../DirectX11/IniText.h"

int main()
{
	const std::wstring cases[] = {
		L"", L"a", L"\n", L"a\n", L"\na\n\nb", L"a\rb\n", std::wstring(L"a\0b\nc", 5),
		L"\u4e2d\u6587\n\U0001f600"
	};
	for (const auto &text : cases) {
		std::wistringstream stream(text);
		std::wstring line;
		std::vector<std::wstring> expected, actual;
		while (std::getline(stream, line))
			expected.push_back(line);
		ForEachIniLine(text, [&](const wchar_t *data, size_t size) {
			actual.emplace_back(data, size);
			return true;
		});
		if (actual != expected)
			return 1;
	}
	unsigned seen = 0;
	ForEachIniLine(L"first\nsecond", [&](const wchar_t *, size_t) { ++seen; return false; });
	if (seen != 1)
		return 1;
	std::cout << "PASS ini line splitting\n";
}
