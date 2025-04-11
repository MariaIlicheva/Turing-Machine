#include "turingmachine.h"
#include <string>
#include <fstream>
#include <iostream>
#include <cstring>
#define ull unsigned long long

TuringMachine::TuringMachine(int tape_size, const char* filename) 
	: tape_size_(tape_size), rules_(nullptr), head_pos_(0), current_state_(0), current_step_(0), max_state_(0)  { 
	load_rules(filename);
}
TuringMachine::~TuringMachine() {
    delete[] rules_;
}

TuringMachine::TuringMachine(const TuringMachine &other)
	: tape_size_(other.tape_size_), head_pos_(other.head_pos_), current_state_(other.current_state_), current_step_(other.current_step_), max_state_(other.max_state_)  { 
	rules_ = new Rule[max_state_ * 2 + 2];
    memcpy(rules_, other.rules_, sizeof(Rule) * (max_state_ * 2 + 2));
}

TuringMachine &TuringMachine::operator=(const TuringMachine &other) {
	if (this != &other) {
		delete[] rules_;
		tape_size_ = other.tape_size_;
		head_pos_ = other.head_pos_;
		current_state_ = other.current_state_;
		current_step_ = other.current_step_;
		max_state_ = other.max_state_;

		rules_ = new Rule[max_state_ * 2 + 2];
		memcpy(rules_, other.rules_, sizeof(Rule) * (max_state_ * 2 + 2));
	}
	return *this;
}

void TuringMachine::load_rules(const char* filename) { //вызывается в конструкторе 
	std::ifstream file(filename);

	if (!file.is_open()) {
		std::cerr << "can not open program file";
		throw std::out_of_range("ea");
	}

	parse_file(filename, max_state_);

	rules_ = new Rule[max_state_ * 2 + 2];
	memset(rules_, 0, sizeof(Rule) * (max_state_ * 2 + 2)); //обнулить массив 
	bool first = true;
	while (file.peek() != EOF) {
		char buf[30];
		file.getline(buf, 30);
		Rule rule;
		
		if (!parse_rule(buf, rule)){
			std::cout << "Error";
			throw std::out_of_range("ea");
		}
		if (first) {
			current_state_ = rule.curr_state_;
			first = false;
		}
		if (rule.in_ == '0') {
			rules_[2*rule.curr_state_] = rule;
		} else {
			rules_[2*rule.curr_state_+1] = rule;
		}

	}
	file.close(); 
}


bool TuringMachine::parse_rule(const char* buf, Rule& rule) {
	int i, j;
	char in, out, dir;
	if (sscanf(buf, "q%d %c -> q%d %c %c", &i, &in, &j, &out, &dir) != 5) {
		return false;
	}

	if (in != '0' && in != '1') return false;
	if (out != '0' && out != '1') return false;
	if (dir != 'L' && dir != 'R' && dir != 'N') return false;

	rule.curr_state_ = i;
	rule.in_ = in;
	rule.out_ = out;
	rule.move_ = dir;
	rule.next_state_ = j;

	return true;
}

void TuringMachine::parse_file(const char* filename, int& max_state) {
	std::ifstream file(filename);
	while (file.peek()!=EOF) {
		char buf[30];
		file.getline(buf, 30);

		int i, j;
		sscanf(buf, "q%d %*d -> q%d %*d %*c", &i, &j);
		max_state = std::max(max_state, std::max(i, j));
	}
	file.close();
}

ull TuringMachine::calc(std::string &tape, ull maxsteps) {
	while (current_step_ < maxsteps) {
		bool found_next = false;
		char curr_in = tape[head_pos_];
		for (int i = 0; i < max_state_ * 2 + 2; ++i) {
			if (rules_[i].move_) {

				if (rules_[i].curr_state_ == current_state_ && rules_[i].in_ == curr_in) {
					tape[head_pos_] = rules_[i].out_;
					if (rules_[i].move_ == 'L') {
						head_pos_ = (head_pos_ + tape_size_ - 1) % tape_size_;
					}
					else if (rules_[i].move_ == 'R') {
						head_pos_ = (head_pos_ + 1) % tape_size_;
					}
					current_state_ = rules_[i].next_state_;
					current_step_++;
					found_next = true;
					break;
				}
			}
		}
		if (!found_next) {
			break;
		}
	}
	if (current_state_ >= maxsteps) {
        std::cerr << "Not applicable";
		throw std::out_of_range("ea");
    }
	return current_step_;
}

std::ostream& operator<<(std::ostream& out, const Rule& X) { 
	out << X.curr_state_ << " " << X.in_ << " " << X.out_ << " " << X.move_ << " " << X.next_state_ << "\n";
    return out;
}