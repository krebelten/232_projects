#include <iostream>
#include <string>
#include <vector>

// Test if 'word' is a full entry in 'word_list' beginning as index 'pos'.
bool AtListPosition(std::string word_list, std::string word, size_t pos)
{
    size_t i = 0;
    size_t start = 0;

    while (start <= word_list.size()) {
        size_t end = word_list.find(',', start);
        if (end == std::string::npos) end = word_list.size();

        std::string sub_word = word_list.substr(start, end - start);

        if (i == pos && sub_word == word) {
            return true; // exact match only
        }
        ++i;

        if (end == word_list.size()) break;
        start = end + 1; // move past comma
    }

    // If pos is out of range
    return false;
}

// Inputs are:
//   word_list - a string that contains a list of comma-separated words.
//   word - a string that contains to word to search for in the list.
//   pos - an optional size_t containing the position to start the search
//         (start at zero if no pos argument is provided)
// Return:
//   The index where 'word' was found as a full entry in word_list -or-
//   std::string::npos if word is not found
//
// Note, must match FULL word.  So "def" would be matched in "abc,def,ghijk,l" or in
// "def,456,ghi,789,jkl", but NOT in "defeated,indefinitely,redefined"
size_t FindInList(std::string word_list, std::string word, size_t pos=0)
{
    size_t i = 0;
    size_t start = 0;

    while (start <= word_list.size()) {
        size_t end = word_list.find(',', start);
        if (end == std::string::npos) end = word_list.size();

        if (i >= pos) {
            std::string sub_word = word_list.substr(start, end - start);
            if (sub_word == word) {
                return i;  // found at position i
            }
        }
        ++i;

        if (end == word_list.size()) break;
        start = end + 1; // move past comma
    }

    return std::string::npos; // not found
}

// Takes two strings and a word list.
// Returns the value of the string found first in the word list.
// Should return "N/A" if neither is in the word list.
std::string GetFirstInList(std::string word_list,
                           std::string word1,
                           std::string word2)
{
    size_t pos1 = FindInList(word_list, word1);
    size_t pos2 = FindInList(word_list, word2);

    if (pos1 == std::string::npos && pos2 == std::string::npos) {
        return "N/A"; // neither found
    }
    else if (pos1 == std::string::npos) {
        return word2; // only word2 found
    }
    else if (pos2 == std::string::npos) {
        return word1; // only word1 found
    }
    else {
        return (pos1 < pos2) ? word1 : word2; // whichever comes first
    }
}

// Takes a word_list and a word and counts the number of times that word
// is found in the list.
size_t CountInList(std::string word_list, std::string word) 
{
    size_t word_count = 0;

    size_t start = 0;
    while (start <= word_list.size()) {
        size_t end = word_list.find(',', start);
        if (end == std::string::npos) end = word_list.size();

        std::string sub_word = word_list.substr(start, end - start);
        if (sub_word == word) {
            ++word_count;
        }

        if (end == word_list.size()) break;
        start = end + 1; // move past comma
    }

    return word_count;
}


// As inputs from std::cin, take in two words.  Then take in a series of comma-separated word_lists.
// For each word list provided, output which of the two words comes first, or "N/A" if neither is in
// the list.  Then output (on the same line) a count of how many times each word appeared.
//
// Example Input:
//   Kansas
//   Virginia
//   Virginia,Wyoming,Vermont
//   NewMexico,Kansas,Alabama,Virginia,NewYork,WestVirginia,Arkansas,Virginia,Utah,Virginia
//   Alaska
//
// Example Output:
//   Virginia 0 1
//   Kansas 1 3
//   N/A 0 0
//
// Note: The second output line has Virginia listed only 3 times, ignoring "WestVirginia"

int main()
{
    std::string word1{};
    std::string word2{};
    std::string word_list{};
    std::vector<std::string> v{};

    std::cin >> word1 >> word2;

    // Collect remaining lines (may read an empty line right after word2)
    while (std::getline(std::cin, word_list)) v.push_back(word_list);

    // Remove the first (likely empty) line, preserving your approach
    if (!v.empty()) v.erase(v.begin());

    for (const std::string& line : v){
        std::string first = GetFirstInList(line, word1, word2);
        size_t count1 = CountInList(line, word1);
        size_t count2 = CountInList(line, word2);
        std::cout << first << ' ' << count1 << ' ' << count2 << "\n";
    }
    
    return 0;
}
