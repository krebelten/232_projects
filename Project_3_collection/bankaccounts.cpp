#include "bankaccounts.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <cmath>

// your gonna need to calculate Daily Periodic rate by dividing
// your apr by 360, so apr can be applied daily

// overdraft fees are applied when your account is bellow zero

double round_to_cent(double dollar)
{
    double power_of_10 = std::pow(10, 2);
    return std::round(dollar * power_of_10) / power_of_10;
    // round_to_cent takes a double and results a double
    // The value returned should be rounded to the nearest cent
    // (and work for negative values too)
}

void deposit(double &account, double deposit_val)
{
    // Balances in this program are represented as doubles (externally).
    // The "deposit" function should take a reference to a double (the balance)
    // and a double (the amount to be deposited). The function should modify
    // the balance to reflect the deposit. The function should not return anything.
    account += deposit_val;
}

bool withdraw(double &account, double withdraw_val)
{
    // The "withdraw" function should take a reference to a double
    // (the balance) and a double (the amount to be withdrawn).
    // The function should modify the balance to reflect the withdrawal
    // (if there is a balance larger than the amount requested).
    // The function should return a bool indicating if the withdraw succeeded
    // (that the balance was reduced).
    if (withdraw_val <= account)
    {
        account -= withdraw_val;
        return true;
    }
    else
    {
        return false;
    }
}

void overdraft(double &account, double withdraw_val)
{
    // The "overdraft" function should take a reference to a double (the balance)
    // and a double (the amount to be withdrawn). The function should modify
    // the balance to reflect the withdrawal (regardless of if there is a
    // balance larger than the amount requested). The function should not return anything.
    // However, there is a $35 fee for performing an overdraft.

    account -= withdraw_val;
    account -= 35.00;
}

double interest_for_month(double account, double apr)
{
    // The "interest_for_month" function should take double (the balance)
    // and a double (the apr). The function should return the interest
    // generated on the balance for one month (one twelfth of the year).
    // the bank keeps fractions of a penny. So be sure to round down to the
    // nearest cent.

    double intrest = account * (apr / 12.00);

    intrest = round_to_cent(intrest);

    return intrest;
}

void string_date_to_int(std::string date_str, int &year, int &month, int &day)
{
    // The "string_date_to_int" function should take a string
    // (representing an ISO 8601 date like "2015-11-30") and three
    // references to ints for the year, month, and day.
    // The function should not return anything,
    // but instead assign the parts of the string into those three ints.
    std::string year_str = date_str.substr(0, 3);
    std::string month_str = date_str.substr(5, 6);
    std::string day_str = date_str.substr(8, 9);

    year = std::stoi(year_str);
    month = std::stoi(month_str);
    day = std::stoi(day_str);
}

int number_of_first_of_months(std::string date_1, std::string date_2)
{
    // The "number_of_first_of_months" function is used to help calculate interest.
    // Interest is accrued on the first of the month. So it is important to know
    // how many times interest has compounded between two dates.
    // This function takes two strings (representing a earlier and later date)
    // and returns the number of times interest will accrue.
    int old_year{};
    int old_month{};
    int old_day{};
    string_date_to_int(date_1, old_year, old_month, old_day);

    int new_year{};
    int new_month{};
    int new_day{};
    string_date_to_int(date_2, new_year, new_month, new_day);

    int total_months = ((old_year - new_year) * 12) + (old_month - new_month);

    if (old_day > 1)
    {
        total_months--;
    }

    if (new_day < 1)
    {
        total_months--;
    }
    int times_intrest_accure = total_months;

    return times_intrest_accure;
}

double interest_earned(double account, double apr, std::string start_date, std::string end_date)
{
    // The "interest_earned" function is used to calculate interest.
    // Interest is accrued on the first of the month.
    // This function has 4 parameters
    // a double (representing the account balance at the begin date),
    // a double (representing the apr (annual percentage rate)),
    // a string (representing a begin date),
    // a string (representing an end date).
    // The function should return a double indicating the amount of interest accrued.
    // Note that interest compounds, meaning that interest earned in earlier months is
    // added to the balance prior to earning interest on later months.
    int total_months = number_of_first_of_months(start_date, end_date);

    double earned_interest{};
    for (int i{}; i <= total_months; ++i)
    {
        double monthly_interest = interest_for_month(account, apr);
        account += monthly_interest;
        earned_interest += monthly_interest;
    }

    return earned_interest;
}

std::string procces_command(std::string command, std::string &starting_date, double &account, double apr)
{
    // The "process_command" function is the last helper function you need to write.
    // It processes a single command (as opposed to the "process_commands" that does many).
    // This function has 4 parameters:
    // a string (representing a line to be processed),
    // a reference to a string (representing the date of the previous line (empty if this is the first time being called)),
    // a reference to a double (representing the previous balance),
    // a double (representing the apr).
    // The function should return a string (possible with multiple lines)
    // indicating the work done to perform the instruction.
    // It should also update the balance to reflect any changes.
    // It should also update the previous_date to the current date of the line it is processing.
    std::vector<std::string> command_pieces{};
    std::stringstream ss{command};
    std::string piece{};

    std::string procced_command_str{};

    while (ss >> piece)
    {
        command_pieces.push_back(piece);
    }

    if (command_pieces.at(1) == "Withdraw")
    {
        double earned_interest{};
        double dollar_amount = dollar_int_conv(command_pieces.at(2));
        if (!starting_date.empty() && account > 0)
        {
            std::string end_date = command_pieces.at(0);
            earned_interest = interest_earned(account, apr, starting_date, end_date);
            bool check = withdraw(account, dollar_amount);

            "On 2017-03-02: Instructed to perform \"Withdraw $1000\"\n"
            "Since 2016-11-02, interest has accrued 4 times.\n"
            "$14.65 interest has been earned.\n"
            "Overdraft!\n";

            // withdraw overdarft interest
            if (check == false)
            {
                overdraft(account, dollar_amount);
                procced_command_str = "On " + command_pieces.at(0) + ": " + "Instructed to perform \"Withdraw " + command_pieces.at(2) + "\n"
                                                                                                                                         "Since " +
                                      starting_date + ", interest has accrued " +
                                      std::to_string(number_of_first_of_months(starting_date, end_date)) +
                                      "  times.\n"
                                      "$" +
                                      std::to_string(earned_interest) + " interest has been earned.\n"
                                                                        "Overdraft!\nBalance: " +
                                      std::to_string(account) + "\n";
                return procced_command_str;
            }
            // withdraw interest
            else
            {
                procced_command_str =
                    "On " + command_pieces.at(0) + ": Instructed to perform \"Withdraw " + command_pieces.at(2) + "\n"
                                                                                                                  "Since " +
                    starting_date + ", interest has accrued " +
                    std::to_string(number_of_first_of_months(starting_date, end_date)) +
                    "  times.\n"
                    "$" +
                    std::to_string(earned_interest) + " interest has been earned.\n"
                                                      "Balance: " +
                    std::to_string(account) + "\n";
                return procced_command_str;
            }
        }
        // withdraw
        else
        {
            bool check = withdraw(account, dollar_amount);
            // withdraw overdraft
            if (check == false)
            {
                overdraft(account, dollar_amount);
                procced_command_str = "On " + command_pieces.at(0) + ": " + "Instructed to perform \"Withdraw " + command_pieces.at(2) + "\nOverdraft!\nBalance: " + std::to_string(account) + "\n";
                return procced_command_str;
            }
            // withdraw
            else
            {
                procced_command_str = "On " + command_pieces.at(0) + ": " + "Instructed to perform \"Withdraw " + command_pieces.at(2) + "\nBalance: " + std::to_string(account) + "\n";
                return procced_command_str;
            }
        }
    }

    if (command_pieces.at(1) == "Deposit")
    {
        double earned_interest{};
        double dollar_amount = dollar_int_conv(command_pieces.at(2));
        if (!starting_date.empty())
        {
            std::string end_date = command_pieces.at(0);
            earned_interest = interest_earned(account, apr, starting_date, end_date);
            deposit(account, dollar_amount);
            procced_command_str = "On " + command_pieces.at(0) + ": Instructed to perform \"Deposit " + command_pieces.at(2) + "\n"
                                                                                                                               "Since " +
                                  starting_date + ", interest has accrued " + std::to_string(number_of_first_of_months(starting_date, end_date)) + "times.\n" + std::to_string(earned_interest) + "interest has been earned.\n"
                                                                                                                                                                                                  "Balance: " +
                                  std::to_string(account) + "\n";
            return procced_command_str;
        }
        else
        {
            deposit(account, dollar_amount);
            procced_command_str = "On " + command_pieces.at(0) + ": "
                                                                 "Instructed to perform \"Deposit " +
                                  command_pieces.at(2) + "\nBalance: " + std::to_string(account) + "\n";
            return procced_command_str;
        }
    }

    "On 2016-09-02: Instructed to perform \"Deposit $500\"\n"
    "Balance: 500.00\n"
    "On 2016-09-02: Instructed to perform \"Withdraw $23.54\"\n"
    "Balance: 476.46\n"
    "On 2016-09-04: Instructed to perform \"Withdraw $58\"\n"
    "Balance: 418.46\n"
    "On 2016-11-02: Instructed to perform \"Deposit $200\"\n"
    "Since 2016-09-04, interest has accrued 2 times.\n"
    "$4.89 interest has been earned.\n"
    "Balance: 623.35\n"
    "On 2017-03-02: Instructed to perform \"Withdraw $1000\"\n"
    "Since 2016-11-02, interest has accrued 4 times.\n"
    "$14.65 interest has been earned.\n"
    "Overdraft!\n"
    "Balance: -397.00\n"
    "On 2019-11-02: Instructed to perform \"Deposit $500\"\n"
    "Since 2017-03-02, interest has accrued 32 times.\n"
    "$0.00 interest has been earned.\n"
    "Balance: 103.00\n";
}

std::vector<std::string> command_vec_crt(std::string commands)
{
    // seperate into each command through string stream, then
    // break each line by white space and push_back into a vector
    // push back that vector into the command vector

    std::vector<std::string> command_vec{};

    std::stringstream ss{commands};
    std::string line{};

    while (std::getline(ss, line))
    {
        if (!line.empty())
        { // skip blank lines
            command_vec.push_back(line);
        }
    }
    return command_vec;
}

double dollar_int_conv(std::string dollar_str)
{
    // there might be problems with doubles and ints
    // project recommned everything be done with int
    dollar_str = dollar_str.substr(1);
    double dollar_num = round_to_cent(std::stod(dollar_str));
    return dollar_num;
}

std::string process_commands(std::string commands, double apr)
{
    double account{};
    std::string processed_comands_ms{};

    std::vector<std::string> command_vec = command_vec_crt(commands);
    std::string starting_date{};

    for (int i{}; i <= command_vec.size() - 1; ++i)
    {
        std::string starting_date = (command_vec.at(i)).substr(0, 9);
        std::string command = command_vec.at(i);
        processed_comands_ms += procces_command(command, starting_date, account, apr);
        processed_comands_ms += "\n";
        starting_date = (command_vec.at(i)).substr(0, 9);
    }
    return processed_comands_ms;
