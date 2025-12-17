#include "input_utils.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>

using namespace std;

namespace input {
namespace {

int promptIntInRange(const string& prompt, int minVal, int maxVal) {
	while (true) {
		cout << prompt;
		string input;
		if (!getline(cin, input)) {
			cout << "Ошибка: не удалось прочитать строку. Попробуйте снова." << endl;
			cin.clear();
			continue;
		}
		istringstream iss(input);
		int value;
		if (!(iss >> value)) {
			cout << "Ошибка: некорректный ввод. Попробуйте ввести число." << endl;
			continue;
		}
		iss >> ws;
		if (iss.peek() != EOF) {
			cout << "Ошибка: некорректный ввод. Введите только число." << endl;
			continue;
		}
		if (value < minVal || value > maxVal) {
			cout << "Ошибка: значение должно быть в диапазоне от " << minVal << " до " << maxVal << "." << endl;
			continue;
		}
		return value;
	}
}

bool promptEpilepsyFlag(const string& prompt) {
	while (true) {
		cout << prompt;
		string input;
		if (!getline(cin, input)) {
			cout << "Ошибка: не удалось прочитать строку. Попробуйте снова." << endl;
			cin.clear();
			continue;
		}
		if (input.length() != 1) {
			cout << "Ошибка: допустимы только символы Y/N." << endl;
			continue;
		}
		char value = static_cast<char>(toupper(input[0]));
		if (value == 'Y') {
			return true;
		}
		if (value == 'N') {
			return false;
		}
		cout << "Ошибка: допустимы только символы Y/N." << endl;
	}
}

bool parseNumber(const string& value, int minVal, int maxVal, int& parsed) {
	if (value.empty()) {
		return false;
	}
	if (!all_of(value.begin(), value.end(), [](unsigned char ch) { return isdigit(ch); })) {
		return false;
	}
	try {
		parsed = stoi(value);
	}
	catch (...) {
		return false;
	}
	return parsed >= minVal && parsed <= maxVal;
}

} // namespace

RunParameters promptUserForParameters() {
	RunParameters params;
	params.frequency = promptIntInRange("Введите частоту 1-30 (линий в секунду) ", 1, 30);
	params.velocity = promptIntInRange("Введите скорость 1-30 (символы в секунду) ", 1, 30);
	params.length = promptIntInRange("Введите длину 1-30 (символов) ", 1, 30);
	params.epilepsy = promptEpilepsyFlag("Включить эпилепсию Y/N (Да/Нет) ");
	params.explosionChance = promptIntInRange("Введите вероятность взрыва 1-1000 ", 1, 1000);
	params.minRadius = promptIntInRange("Введите минимальный радиус взрыва 1-10 ", 1, 10);
	params.maxRadius = promptIntInRange("Введите максимальный радиус взрыва (не меньше минимального, максимум 10) ", params.minRadius, 10);
	return params;
}

bool parseCommandLineParameters(const vector<string>& args, RunParameters& outParams, string& errorMessage) {
	const string genericError = "Ошибка: некорректные параметры командной строки. Введите значения повторно.";
	if (args.size() != 7) {
		errorMessage = genericError;
		return false;
	}

	int freq = 0;
	int vel = 0;
	int len = 0;
	int chance = 0;
	int minR = 0;
	int maxR = 0;
	if (!parseNumber(args[0], 1, 30, freq) ||
		!parseNumber(args[1], 1, 30, vel) ||
		!parseNumber(args[2], 1, 30, len) ||
		!parseNumber(args[4], 1, 1000, chance) ||
		!parseNumber(args[5], 1, 10, minR) ||
		!parseNumber(args[6], 1, 10, maxR)) {
		errorMessage = genericError;
		return false;
	}
	if (args[3].size() != 1) {
		errorMessage = genericError;
		return false;
	}
	if (maxR < minR) {
		errorMessage = "Ошибка: максимальный радиус не может быть меньше минимального.";
		return false;
	}
	char epilepsy = static_cast<char>(toupper(args[3][0]));
	if (epilepsy != 'Y' && epilepsy != 'N') {
		errorMessage = genericError;
		return false;
	}

	outParams.frequency = freq;
	outParams.velocity = vel;
	outParams.length = len;
	outParams.epilepsy = (epilepsy == 'Y');
	outParams.explosionChance = chance;
	outParams.minRadius = minR;
	outParams.maxRadius = maxR;
	errorMessage.clear();
	return true;
}

} // namespace input
