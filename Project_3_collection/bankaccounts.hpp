#ifndef BANKACCOUNTS_HPP // include guard
#define BANKACCOUNTS_HPP

#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <cmath>

// Function declarations (prototypes)
std::string process_commands(std::string commands, double apr);
std::vector<std::string> command_vec_crt(std::string commands);
double dollar_int_conv(std::string dollar_str);
double round_to_cent(double dollar);
void deposit(double &account, double deposit_val);
bool withdraw(double &account, double withdraw_val);
void overdraft(double &account, double withdraw_val);
double interest_for_month(double account, double apr);
void string_date_to_int(std::string date_str, int &year, int &month, int &day);
int number_of_first_of_months(std::string date_1, std::string date_2);
double interest_earned(double account, double apr, std::string start_date, std::string end_date);
std::string procces_command(std::string command, std::string &starting_date, double &account, double apr);

#endif