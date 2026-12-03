#pragma once

#include <string>

namespace console
{
	std::string readLine(const std::string& prompt);
	int readInt(const std::string& prompt, int min, int max);
	double readDouble(const std::string& prompt);
	double readDouble(const std::string& prompt, double min, double max);
	bool readYesNo(const std::string& prompt);
}
