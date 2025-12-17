#include <iostream>
#include <stdlib.h>
#include <time.h>
#include "app_manager.h"
#include <chrono>
using namespace std;

int main(int argc, char** argv) {
	if (argc == 1) {
		app_manager manager;
	}
	else if (argc == 4) {
		app_manager manager(argv[1], argv[2], argv[3]);
	}
	else {
		cout << "Использование: " << argv[0] << " [скорость длина эпилепсия]" << endl;
		cout << "Или без аргументов для интерактивного ввода" << endl;
		return 1;
	}
}