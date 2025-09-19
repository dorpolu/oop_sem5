#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include "app_manager.h"
using namespace std;

int main(int argc, char** argv) {
	if (argc == 1) {
		app_manager manager;
	}
	else {
		app_manager manager(argv[1], argv[2], argv[3]);
	}
}