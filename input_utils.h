#pragma once

#include <string>
#include <vector>

namespace input {

struct RunParameters {
	int frequency = 0;
	int velocity = 0;
	int length = 0;
	bool epilepsy = false;
	int explosionChance = 0;
	int minRadius = 0;
	int maxRadius = 0;
};

RunParameters promptUserForParameters();
bool parseCommandLineParameters(const std::vector<std::string>& args, RunParameters& outParams, std::string& errorMessage);

} // namespace input

