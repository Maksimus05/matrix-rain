#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <string>
#include "app_manager.h"
#include <chrono>
using namespace std;

int main(int argc, char** argv) {
	if (argc > 1) {
		string firstArg = argv[1];
		if (firstArg == "--help") {
			cout << "Использование:\n";
			cout << "  " << argv[0] << "                - интерактивный режим ввода параметров\n";
			cout << "  " << argv[0] << " <freq> <speed> <length> <Y|N> <explosionChance> <minRadius> <maxRadius>\n";
			cout << "      freq            : частота появления линий (1-30 линий/с)\n";
			cout << "      speed           : скорость движения линий (1-30 символов/с)\n";
			cout << "      length          : длина линии (1-30 символов)\n";
			cout << "      Y|N             : режим эпилепсии (Y/y - включено, N/n - выключено)\n";
			cout << "      explosionChance : вероятность взрыва (1-1000)\n";
			cout << "      minRadius       : минимальный радиус взрыва (1-10)\n";
			cout << "      maxRadius       : максимальный радиус взрыва (minRadius-10)\n";
			cout << "Пример: " << argv[0] << " 3 23 8 Y 250 2 6\n";
			return 0;
		}
	}

	if (argc == 1) {
		app_manager manager;
	}
	else if (argc == 8) {
		app_manager manager(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
	}
	else {
		cout << "Использование: " << argv[0] << " [частота скорость длина эпилепсия вероятность минРадиус максРадиус]" << endl;
		cout << "Или без аргументов для интерактивного ввода" << endl;
		return 1;
	}
}
