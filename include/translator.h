#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <utility>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>
#include <cmath>
#include <sstream>
#include "stack.h"

const int MaxLength = 255;

class TTranslator {
	char formula[MaxLength];
	char postfixForm[MaxLength*2];

	enum class type {
		START,
		NUM,
		OP,
		OPEN,
		CLOSE
	};

	enum class dotCheck {
		START,
		INT,
		ZERO,
		DOT,
		FRAC
	};

	int getPriority(char c) const noexcept {
		switch (c) {
		case '(': return 1;
		case ')': return 2;
		case '+':
		case '-': return 3;
		case '*':
		case '/': return 4;
		default: return 0;
		}
	}

	bool isOperator(char c) const noexcept {
		return c == '+' || c == '-' || c == '*' || c == '/';
	}

	bool isNum(char c) const noexcept {
		return c != '\0' && (std::isdigit(c) || c == '.');
	}
public:
	TTranslator(const char form[] = "") {
		if (std::strlen(form) >= MaxLength) throw std::out_of_range("formula is too long");
		std::strcpy(formula, form);
		postfixForm[0] = '\0';
	}

	const char* getFormula() const noexcept { return formula; }
	const char* getPostfix() const noexcept { return postfixForm; }

	//проверка скобок
	int formulaChecker(int brackets[] = nullptr, int size = MaxLength) {
		TStack<int> s(MaxLength);
		int errors = 0;
		for (size_t i = 0; formula[i] != '\0'; ++i) {
			if (formula[i] == '(') s.Put(i + 1);
			else if (formula[i] == ')') {
				if (s.isEmpty()) {
					if (brackets != nullptr) brackets[errors] = i + 1;
					++errors;
				}
				else s.Get();
			}
		}
		while (!s.isEmpty()) {
			int pos = s.Get();
			if (brackets != nullptr) brackets[errors] = pos;
			++errors;
		}
		return errors;
	}
	//перевод в обратную польскую
	int formulaConverter() {
		if (formulaChecker() != 0 || !checkSyntax()) 
			throw std::invalid_argument("formula error");
		TStack<char> s(MaxLength);
		size_t j = 0;
		for (size_t i = 0; formula[i] != '\0'; ++i) {
			char c = formula[i];
			if (c == ' ') continue;
			if (std::isdigit(c) || c == '.') {
				while (isNum(formula[i]))
					postfixForm[j++] = formula[i++];
				postfixForm[j++] = ' ';
				--i;
			}
			else if (c == '(') s.Put(c);
			else if (c == ')') {
				while (!s.isEmpty() && s.top() != '(')
					postfixForm[j++] = s.Get();
				s.Get();
			}
			else if (isOperator(c)) {
				while (!s.isEmpty() && getPriority(s.top()) >= getPriority(c))
					postfixForm[j++] = s.Get();
				s.Put(c);
			}
			else throw std::invalid_argument("invalid argument");
		}
		while (!s.isEmpty()) postfixForm[j++] = s.Get();
		postfixForm[j] = '\0';
		return 0;
	}

	double formulaCalculator() {
		if (postfixForm[0] == '\0') formulaConverter();
		TStack<double> s(MaxLength);
		for (size_t i = 0; postfixForm[i] != '\0'; ++i) {
			char c = postfixForm[i];
			if (c == ' ') continue;
			if (std::isdigit(c) || c == '.') {
				std::string numBuffer;
				while (isNum(postfixForm[i]))
					numBuffer += postfixForm[i++];
				--i;
				std::istringstream iss(numBuffer);
				iss.imbue(std::locale::classic());
				double val = 0.0;
				iss >> val;
				s.Put(val);
			}
			else if (isOperator(c)) {
				if (s.getSize() < 2) throw std::invalid_argument("Ќедостаточно операндов");
				double r = s.Get();
				double l = s.Get();
				switch (c) {
				case '+': s.Put(l + r); break;
				case '-': s.Put(l - r); break;
				case '*': s.Put(l * r); break;
				case '/':
					if (r == 0.0) throw std::runtime_error("ƒеление на ноль невозможно");
					s.Put(l / r); break;
				}
			}
		}
		if (s.getSize() != 1) throw std::invalid_argument("Ќекорректное выражение");
		return s.Get();
	}
	//проверка формулы на правильность синтаксиса
	bool checkSyntax() const {
		type prev = type::START;
		for (size_t i = 0; formula[i] != '\0'; ++i) {
			char c = formula[i];
			if (c == ' ') continue;
			type curr;
			if (std::isdigit(c) || c == '.') {
				curr = type::NUM;
				dotCheck state = dotCheck::START;
				while (isNum(formula[i])) {
					if (formula[i] == '0' && state == dotCheck::START) {
						state = dotCheck::ZERO;
					}
					else if (std::isdigit(formula[i])) {
						if (state == dotCheck::START || state == dotCheck::INT)
							state = dotCheck::INT;
						else if (state == dotCheck::DOT || state == dotCheck::FRAC)
							state = dotCheck::FRAC;
						else return false;
					}
					else if (formula[i] == '.') {
						if (state == dotCheck::INT || state == dotCheck::ZERO) 
							state = dotCheck::DOT;
						else return false;
					}
					++i;
				}
				--i;
				if (state != dotCheck::ZERO && state != dotCheck::INT && state != dotCheck::FRAC) return false;
			}
			else if (isOperator(c)) curr = type::OP;
			else if (c == '(') curr = type::OPEN;
			else if (c == ')') curr = type::CLOSE;
			else return false;

			switch (prev) {
			case type::START:
			case type::OPEN:
			case type::OP: 
				if (curr != type::NUM && curr != type::OPEN) return false; break;
			case type::NUM:
			case type::CLOSE: 
				if (curr != type::OP && curr != type::CLOSE) return false; break;
			}
			prev = curr;
		}
		return prev == type::NUM || prev == type::CLOSE;
	}
};
