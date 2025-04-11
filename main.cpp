#include <iostream>
#include <fstream>
#include <cstring>
#include "turingmachine.h"

int main(int argc, char* argv[]){
	if (argc < 4) {
		std::cout << "not enough arguments";
		return 0;
	}
	const char* filename = argv[1];
	int tape_size = std::stoi(argv[2]);
	ull max_steps = std::stoull(argv[3]);
	

	try {
        TuringMachine TM(tape_size, filename);
        std::string tape(tape_size, '0');

		ull max_s = TM.calc(tape, max_steps);
		if (max_s >= max_steps) {
			std::cout << "Not applicable\n";
			return 0;
		}
		std::cout << max_s << '\n';
		int start = TM.getHeadPos();
		int last = -1;
		for (int i = 0; i < tape_size; ++i) {
			if (tape[start] == '1') last = start;
			start = (start + 1) % tape_size;
		}
		if (last == -1) {
			std::cout << 0 << std::endl;
			return 0;
		}

		char * result = new char[tape_size];
		memset(result, 0, tape_size);
		int i = 0;
		start = TM.getHeadPos();
		//std::cout << "start: " << start << " last: " << last << '\n';
		while (true) {
			result[i] = tape[start];
			//std::cout << result << std::endl;
			i++;
			if (start == last) {
				break;
			}
			start = (start + 1) % tape_size;
			//std::cout << "start " <<  start << '\n';
		}
		result[i] = '\0';
		std::cout << result << '\n';
		delete[] result;

    } catch (...) {
		
        return 0;
    }
  	return 0;
}
