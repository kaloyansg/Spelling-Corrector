#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>

#define MAXCHARS 1000
#define SOURCE "source.txt"
unsigned sourceWordsNum{ 0 };
std::map<std::string, unsigned> dictionary;

void generateDictionary()
{
	std::ifstream file(SOURCE);
	if (!file)
	{
		std::cerr << "Invalid file";
		exit;
	}
	std::string currWord;
	char ch;

	while (file.get(ch))
	{
		if ((ch >= 'a' && ch <= 'z') || ch == '\'')
		{
			currWord.push_back(ch);
		}
		else if (ch >= 'A' && ch <= 'Z')
		{
			currWord.push_back(ch + 32);
		}
		else
		{
			if (currWord.length() > 0)
			{
				dictionary[currWord]++;
				++sourceWordsNum;
			}
			currWord.clear();
		}
	}
	file.close();
}

void tokenize(std::vector<std::string>& text, char* input)
{
	std::string currWord;

	while (input && *input != '\0')
	{
		if ((*input >= 'a' && *input <= 'z') || *input == '\'')
			currWord.push_back(*input);
		else if (*input >= 'A' && *input <= 'Z')
			currWord.push_back(*input + 32);
		else if (*input == ' ')
		{
			if (currWord.length() > 0)
			{
				text.push_back(currWord);
				currWord.clear();
			}
		}
		else if (isdigit(*input))
		{
			if (currWord.length() > 0)
			{
				text.push_back(currWord);
				currWord.clear();
			}
			while (isdigit(*input))
			{
				currWord.push_back(*input);
				++input;
			}
			text.push_back(currWord);
			currWord.clear();
			continue;
		}
		else
		{
			if (currWord.length() > 0)
			{
				text.push_back(currWord);
				currWord.clear();
			}
			currWord.push_back(*input);
			text.push_back(currWord);
			currWord.clear();
		}
		++input;
	}
	if (currWord.length() > 0)
	{
		text.push_back(currWord);
		currWord.clear();
	}
}

double wordPriority(std::string word)
{
	return dictionary[word] / (double)sourceWordsNum;
}

void knownWords(std::set<std::string>& words)
{
	for (auto currWord = words.begin(); currWord != words.end(); )
	{
		if (dictionary.find(*currWord) == dictionary.end())
			currWord = words.erase(currWord);
		else
			++currWord;
	}
}

std::set<std::string> mutations1(const std::string& word)
{
	std::vector<std::pair<std::string, std::string>> splits;
	unsigned len = word.length();
	for (size_t i = 0; i <= len; ++i)
		splits.push_back({ word.substr(0, i), word.substr(i) });

	std::vector<std::string> deletes;
	len = splits.size();
	for (size_t i = 0; i < len; ++i)
		if (splits[i].second.length() > 0)
			deletes.push_back(splits[i].first + splits[i].second.substr(1));

	std::vector<std::string> transposes;
	for (size_t i = 0; i < len; ++i)
		if (splits[i].second.length() > 1)
			transposes.push_back(splits[i].first + splits[i].second[1] + splits[i].second[0] + splits[i].second.substr(2));

	std::vector<std::string> replaces;
	for (size_t i = 0; i < len; ++i)
		for (size_t c = 97; c <= 122; ++c)
			if (splits[i].second.length() > 0)
				replaces.push_back(splits[i].first + (char)c + splits[i].second.substr(1));

	std::vector<std::string> inserts;
	for (size_t i = 0; i < len; ++i)
		for (size_t c = 97; c <= 122; ++c)
			inserts.push_back(splits[i].first + (char)c + splits[i].second);

	std::set<std::string> result;
	result.insert(deletes.begin(), deletes.end());
	result.insert(transposes.begin(), transposes.end());
	result.insert(replaces.begin(), replaces.end());
	result.insert(inserts.begin(), inserts.end());
	return result;
}

std::set<std::string> mutations2(const std::string& word)
{
	std::set<std::string> mutations = mutations1(word);
	std::set<std::string> result;
	for (const std::string& currMut : mutations)
	{
		std::set<std::string> currSet = mutations1(currMut);
		result.insert(currSet.begin(), currSet.end());
	}
	return result;
}

std::set<std::string> candidates(const std::string& word)
{
	std::set<std::string> result;
	std::set<std::string> mut1 = mutations1(word);
	knownWords(mut1);
	//std::set<std::string> mut2 = mutations2(word);
	//knownWords(mut2);
	result.insert(mut1.begin(), mut1.end());
	//result.insert(mut2.begin(), mut2.end());
	return result;
}

void correctWord(std::string& word)
{
	if (dictionary.find(word) == dictionary.end())
	{
		std::string maxWord;
		double maxP = 0;
		std::set<std::string> wordCandidates = candidates(word);
		for (auto currWord = wordCandidates.begin(); currWord != wordCandidates.end(); )
		{
			if (wordPriority(*currWord) > maxP)
			{
				maxWord = *currWord;
				maxP = wordPriority(*currWord);
			}
			++currWord;
		}
		if (maxP != 0)
			word = maxWord;
	}
}

void print(std::vector<std::string> text)
{
	bool fullstop = true;
	for (size_t i = 0; i < text.size(); ++i)
	{
		if (text[i].length() > 1)
			correctWord(text[i]);
		else  if (text[i] == "i")
			text[i] = "I";

		if (fullstop && text[i] != "I")
			text[i][0] = (text[i][0] - 32);

		//if (text[i].length() == 1)
		{
			if (text[i][0] == ',')
				std::cout << text[i];
			else if (text[i][0] == '(' || text[i][0] == '[' || text[i][0] == '{')
				std::cout << " " << text[i];
			else if (text[i][0] == ')' || text[i][0] == ']' || text[i][0] == '}')
				std::cout << text[i] << " ";
			else if (text[i][0] == '\"')
				std::cout << " " << text[i] << "";
			else if (text[i][0] == '.' || text[i][0] == '?' || text[i][0] == '!')
			{
				std::cout << text[i];
				fullstop = 1;
				continue;
			}
			else
				std::cout << " " << text[i];
		}
		//else
			//std::cout << " " << text[i];
		fullstop = 0;
	}
}

int main()
{
	generateDictionary();
	std::cout << "Enter your text (max 1000 charachters): ";
	char* input = new char[MAXCHARS + 1];
	std::cin.getline(input, MAXCHARS);
	std::vector<std::string> text;
	tokenize(text, input);
	delete[] input;

	std::cout << "\nResult: ";
	print(text);
	return 0;
}