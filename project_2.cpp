#include <iostream>
#include <string>
#include <sstream>
#include <vector>

// GOAL: write a program that combines words with matching ends and begginings

// more than one word can be combined, so maybe try iterating word by word, and then char by char

// input 1: Ferrets are really super cool.   output 1: Ferrets areally super cool.


int NumberOfCharactersOverlap(std::string word1, std::string word2){

    int overlap_count = 0;
    int max_overlap = std::min(word1.size(), word2.size());
    for (int len = 1; len <= max_overlap; ++len) {
        if (word1.compare(word1.size() - len, len, word2, 0, len) == 0) {
            overlap_count = len; // keep the largest so far
        }
    }

    return overlap_count;
}

std::vector<std::string> string_compression(std::string sentence) {
    std::stringstream ss(sentence);
    std::vector<std::string> words;
    std::string word;

    while (ss >> word) {
        words.push_back(word);
    }

    // Walk through, merging overlaps
    size_t i = 0;
    while (i + 1 < words.size()) {
        int k = NumberOfCharactersOverlap(words[i], words[i + 1]);
        if (k > 0) {
            // append only the non-overlapping suffix of the next word
            words[i] += words[i + 1].substr(static_cast<size_t>(k));
            words.erase(words.begin() + (i + 1));
            // don't increment i; try to merge the new words[i] with the next one too
        } else {
            ++i;
        }
    }

    return words;
}

std::string vector_to_string(std::vector<std::string> words){

    std::string compressed_sentence{};

    int i{};
    while (i<=words.size()-1){
        if(i!=words.size()-1){
            compressed_sentence+= words.at(i)+" ";
            ++i;
        }
        else{
           compressed_sentence+= words.at(i); 
           ++i;
        }

    }


    return compressed_sentence;
}


int main() {
    std::string sentence;

    // Keep reading lines until EOF
    while (std::getline(std::cin, sentence)) {
        std::vector<std::string> words = string_compression(sentence);
        std::cout << vector_to_string(words) << "\n";
    }

    return 0;
}


