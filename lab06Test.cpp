#include "WordCount.h"
#include "tddFuncs.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    cout << "WordCount Tests" << endl;
    
    ASSERT_TRUE(WordCount::isWordChar('a'));
    ASSERT_TRUE(WordCount::isWordChar('Z'));
    ASSERT_TRUE(!WordCount::isWordChar('0'));
    ASSERT_TRUE(!WordCount::isWordChar('-'));

    ASSERT_EQUALS("hello", WordCount::makeValidWord("Hello"));
    ASSERT_EQUALS("monkeys", WordCount::makeValidWord("12mOnkEYs-$"));
    ASSERT_EQUALS("can't", WordCount::makeValidWord("can't"));
    ASSERT_EQUALS("good-hearted", WordCount::makeValidWord("good-hearted"));
    ASSERT_EQUALS("", WordCount::makeValidWord("123"));
    
    WordCount wc;
    ASSERT_EQUALS(0, wc.getTotalWords());
    ASSERT_EQUALS(0, wc.getNumUniqueWords());

    ASSERT_EQUALS(1, wc.incrWordCount("hello"));
    ASSERT_EQUALS(1, wc.getTotalWords());
    ASSERT_EQUALS(1, wc.getNumUniqueWords());
    ASSERT_EQUALS(1, wc.getWordCount("hello"));

    ASSERT_EQUALS(2, wc.incrWordCount("Hello"));
    ASSERT_EQUALS(2, wc.getTotalWords());
    ASSERT_EQUALS(1, wc.getNumUniqueWords());

    ASSERT_EQUALS(1, wc.decrWordCount("hello"));
    ASSERT_EQUALS(1, wc.getTotalWords());
    ASSERT_EQUALS(0, wc.decrWordCount("hello"));
    ASSERT_EQUALS(0, wc.getTotalWords());
    ASSERT_EQUALS(-1, wc.decrWordCount("nonexistent"));
    
    wc.incrWordCount("apple");
    wc.incrWordCount("banana");
    wc.incrWordCount("apple");
    ASSERT_EQUALS(3, wc.getTotalWords());
    ASSERT_EQUALS(2, wc.getNumUniqueWords());
    ASSERT_EQUALS(2, wc.getWordCount("apple"));
    
    ASSERT_EQUALS(0, wc.incrWordCount("123"));
    ASSERT_EQUALS(0, wc.getWordCount("123"));
    
    cout << "All tests passed." << endl;
    return 0;
}
