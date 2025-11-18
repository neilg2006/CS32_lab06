// WordCount.cpp

#include "WordCount.h"

using namespace std;

// Default constructor
WordCount::WordCount() {}

// Simple hash function. Do not modify.
size_t WordCount::hash(std::string word) const {
	size_t accumulator = 0;
	for (size_t i = 0; i < word.size(); i++) {
		accumulator += word.at(i);
	}
	return accumulator % CAPACITY;
}

int WordCount::getTotalWords() const {
	int total = 0;
	for (size_t i = 0; i < CAPACITY; i++) {
		for (size_t j = 0; j < table[i].size(); j++) {
			total += table[i][j].second;
		}
	}
	return total;
}

int WordCount::getNumUniqueWords() const {
	int unique = 0;
	for (size_t i = 0; i < CAPACITY; i++) {
		unique += table[i].size();
	}
	return unique;
}

int WordCount::getWordCount(std::string word) const {
	std::string validWord = makeValidWord(word);
	if (validWord.empty()) {
		return 0;
	}
	
	size_t index = hash(validWord);
	const std::vector<std::pair<std::string, int> >& bucket = table[index];
	
	for (size_t i = 0; i < bucket.size(); i++) {
		if (bucket[i].first == validWord) {
			return bucket[i].second;
		}
	}
	
	return 0;
}
	
int WordCount::incrWordCount(std::string word) {
	std::string validWord = makeValidWord(word);
	if (validWord.empty()) {
		return 0;
	}
	
	size_t index = hash(validWord);
	std::vector<std::pair<std::string, int> >& bucket = table[index];
	
	for (size_t i = 0; i < bucket.size(); i++) {
		if (bucket[i].first == validWord) {
			bucket[i].second++;
			return bucket[i].second;
		}
	}

	bucket.push_back(std::make_pair(validWord, 1));
	return 1;
}

int WordCount::decrWordCount(std::string word) {
	std::string validWord = makeValidWord(word);
	if (validWord.empty()) {
		return -1;
	}
	
	size_t index = hash(validWord);
	std::vector<std::pair<std::string, int> >& bucket = table[index];
	
	for (size_t i = 0; i < bucket.size(); i++) {
		if (bucket[i].first == validWord) {
			if (bucket[i].second > 1) {
				bucket[i].second--;
				return bucket[i].second;
			} else {
				bucket.erase(bucket.begin() + i);
				return 0;
			}
		}
	}
	
	return -1;
}

bool WordCount::isWordChar(char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

std::string WordCount::makeValidWord(std::string word) {
	std::string result = "";
	
	for (size_t i = 0; i < word.size(); i++) {
		char c = word[i];
		if (isWordChar(c) || c == '-' || c == '\'') {
			result += c;
		}
	}

	while (!result.empty() && !isWordChar(result[0])) {
		result = result.substr(1);
	}
	while (!result.empty() && !isWordChar(result[result.size() - 1])) {
		result = result.substr(0, result.size() - 1);
	}
	
	for (size_t i = 0; i < result.size(); i++) {
		if (result[i] >= 'A' && result[i] <= 'Z') {
			result[i] = result[i] - 'A' + 'a';
		}
	}
	
	return result;
}
