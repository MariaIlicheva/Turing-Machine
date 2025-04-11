#ifndef TURINGMACHINE_H
#define TURINGMACHINE_H
#include <string>
#include <fstream>
#include <iostream>
#define ull unsigned long long

struct Rule {
    int  curr_state_ : 16;
    char in_;
	char out_;
    char move_;
	int next_state_ : 16;
};

std::ostream& operator<<(std::ostream& out, const Rule& X);

class TuringMachine {
	int tape_size_; // размер ленты tape_size
	Rule* rules_; // правила машины rules, массив типа rule Rule* rules = new Rule[max_state_+1]
	int head_pos_; // текущее положение головки head_pos
	int current_state_;// текущее состояние машины current_state
	ull current_step_; // текущее количество тактов (количество выполненых шагов) 
	int max_state_; //длина массива правил

	void load_rules(const char* filename);
	static bool parse_rule(const char* buf, Rule& rule);
	static void parse_file(const char* filename, int& max_state);

public:
    TuringMachine(int tape_size, const char* filename);
	~TuringMachine();

    TuringMachine(const TuringMachine &other); 
    TuringMachine &operator=(const TuringMachine &other);

    ull calc(std::string &tape, ull maxsteps);
	int getHeadPos() const { return head_pos_; }
	
};

#endif