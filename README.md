# Spelling Corrector

Course project in **Artificial Intelligence**\
Faculty of Mathematics and Informatics\
Sofia University "St. Kliment Ohridski"

**Student:** Kaloyan Svetoslavov Georgiev, 8MI0400123\
**Year:** 2025

------------------------------------------------------------------------

## 📌 Problem Description

The goal of this project is to develop a program for automatic spelling
correction of input text.\
The system should: - accept user input (a word or text), - analyze each
word, - when necessary, suggest a correction based on a probabilistic
language model.

The model is built through preprocessing of a large text source
(`source.txt`) containing representative language data. The main
objective is to correct the most common spelling mistakes by selecting
the most probable word in a given context.

------------------------------------------------------------------------

## ⚙️ Algorithms Used

The dictionary is built by analyzing an input text file
(`source.txt`): - normalization of words (lowercase), - counting their
occurrences, - building a dictionary with frequencies and the total
number of words (used for probability calculations).

### Correction Steps

1.  **Generating mutations** -- possible variants of the incorrect word
    through:

    -   deleting a character,
    -   swapping adjacent characters,
    -   replacing a character with another,
    -   inserting a character.

2.  **Functions used:**

    -   `mutations1(word)` -- all words with one error.
    -   `mutations2(word)` -- words with two errors (recursive
        application of `mutations1`).

3.  **Filtering known words** -- `knownWords()` selects only valid words
    from the dictionary.

4.  **Choosing the most probable word** -- from the filtered candidates,
    the one with the highest frequency is selected.

------------------------------------------------------------------------

## 🖥️ Program Implementation

Main components:

-   `generateDictionary()` -- builds the dictionary from `source.txt`:
    -   normalizes the words,
    -   counts occurrences,
    -   stores the total number of words.
-   `tokenize()` -- splits the input text into words, numbers, and
    punctuation while normalizing letters.
-   `correctWord(word)` -- the main correction function:
    -   calls `mutations1()` and `mutations2()`,
    -   filters using `knownWords()`,
    -   selects the word with the highest probability.
-   `mutations1()` and `mutations2()` -- generate variants with one or
    two errors.
-   `knownWords()` -- returns only words present in the dictionary.
-   `sourceWordsNum` -- a global variable containing the total number of
    words (used for probability calculations).

The program returns the result while preserving correct punctuation and
capitalization (e.g., "I" is always capitalized and sentences begin with
a capital letter).

------------------------------------------------------------------------

## 📖 Examples

### Example 1

**Input:**

    I saiyd tu the ladi thad I ws noot the one, buut shi sayd I wus.

**Output:**

    I said to the lady that I was not the one, but she said I was.

------------------------------------------------------------------------

### Example 2

**Input:**

    I realy like programing in pyton.

**Output:**

    I really like programming in python.

**Explanation:**\
- "realy" → "really" (adding "l")\
- "programing" → "programming" (adding "m")\
- "pyton" → "python" (adding "h")

------------------------------------------------------------------------

### Example 3 -- Using a Different Dictionary

When using a dictionary built from medical articles:\
- "tummor" → "tumor" (American English)\
- or → "tumour" (British English), depending on the corpus.

------------------------------------------------------------------------

## 📚 References

-   Norvig, Peter. *How to Write a Spelling Corrector*,
    http://norvig.com/spell-correct.html (accessed: June 1, 2025).
-   The input `source.txt` file -- a text corpus containing
    representative language material (e.g., Project Gutenberg,
    scientific publications, or news websites).
