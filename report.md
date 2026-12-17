# Experimental Evaluation of Exact String Matching Algorithms on Arabic and English Text

## Abstract

Exact string matching is a fundamental problem in computer science, particularly in text processing and information retrieval. This project presents an experimental study of several string matching algorithms on Arabic and English text, focusing on the effect of text representation. The evaluated algorithms include Naive String Matching, Knuth-Morris-Pratt (KMP), Boyer-Moore-Horspool (BMH), Aho-Corasick, and the C++ Standard Library search baseline. Experiments consider two representations: UTF-8 byte sequences and Unicode code points. The implementations were developed in C++ and compiled using optimization level O2. Preliminary measurements show that the fastest algorithm depends on the tested input and implementation. In the current small samples, the Naive implementation achieved lower measured execution times than KMP and BMH, while the standard library baseline was competitive or faster. The results also demonstrate that comparison counts do not necessarily predict execution time. Because the experiments use small manually prepared text samples, the findings are preliminary and cannot be generalized to large-scale Arabic or English corpora.

**Keywords:** Exact String Matching, Arabic Text, Unicode, UTF-8, KMP, BMH, Aho-Corasick.

## 1. Introduction

String matching is the process of finding a pattern inside a larger text. It is widely used in text editors, search engines, information retrieval systems, and data processing applications.

The problem becomes particularly interesting when text is represented using different character encodings. UTF-8 represents Unicode characters using variable-length byte sequences, whereas Unicode code-point processing treats each decoded code point as a separate symbol.

Arabic text provides an interesting case because Arabic characters commonly require multiple bytes in UTF-8. Therefore, byte-based and code-point-based processing may behave differently in terms of input length and algorithm operations.

This project investigates the following research questions:

1. How do Naive, KMP, and BMH compare on the tested Arabic and English texts?
2. Does processing UTF-8 bytes instead of Unicode code points change the observed performance?
3. Do fewer character comparisons necessarily result in lower execution time?
4. How does a standard library search implementation compare with manually implemented algorithms?

## 2. Related Work

Classical exact string matching has been studied extensively.

Knuth, Morris, and Pratt introduced KMP, which uses information about previously matched pattern prefixes to avoid unnecessary comparisons.

Boyer and Moore introduced a search method that compares characters from right to left and uses information from mismatches to skip text positions. Horspool later presented a practical simplified variant of this approach.

Aho and Corasick introduced a finite-state approach for locating multiple keywords in a text during a single scan. This makes the algorithm particularly relevant to multi-pattern searching.

Sunday proposed another substring search method based on shifts determined by the character following the current search window.

More recent surveys and books discuss the classification, theoretical properties, and practical behavior of string matching algorithms. These works provide the theoretical background for the present experimental comparison.

## 3. Methodology

### 3.1 Algorithms

The project includes the following implementations:

- Naive String Matching.
- Knuth-Morris-Pratt (KMP).
- Boyer-Moore-Horspool (BMH).
- Aho-Corasick for multiple-pattern matching.
- C++ standard library search using std::search.

### 3.2 Text Representations

Two representations were considered:

**UTF-8 Bytes:** The input is processed as a sequence of unsigned bytes.

**Unicode Code Points:** The UTF-8 input is decoded into a sequence of Unicode code points before searching.

### 3.3 Experimental Data

The experiments use two small manually prepared text files:

- arabic.txt
- english.txt

The files contain short paragraphs related to artificial intelligence, machine learning, algorithms, and computer science.

These files are used as controlled demonstration inputs, not as representative language corpora.

### 3.4 Implementation Environment

- Programming Language: C++.
- Standard: C++17.
- Compiler optimization: -O2.
- Benchmark repetitions: 10,000 per run.
- Number of measured runs: 5.
- Reported time statistic: Median.
- Additional statistics: Minimum and Maximum.

### 3.5 Evaluation Metrics

The evaluation records:

- Pattern position.
- Number of character comparisons for manually instrumented algorithms.
- Median execution time.
- Minimum execution time.
- Maximum execution time.

The comparison counter is not available for std::search, so its comparison count is reported as unavailable.

## 4. Experimental Results

### 4.1 Execution Time

All times below are in microseconds.

| Language | Representation |  Naive |    KMP |    BMH | std::search |
| -------- | -------------- | -----: | -----: | -----: | ----------: |
| Arabic   | Bytes          | 0.0128 | 0.1122 | 1.2664 |      0.0204 |
| Arabic   | Unicode        | 0.0176 | 0.1509 | 0.8578 |      0.0083 |
| English  | Bytes          | 0.1279 | 0.3488 | 1.1128 |      0.0573 |
| English  | Unicode        | 0.1242 | 0.2498 | 1.0277 |      0.0365 |

### 4.2 Character Comparisons

| Language | Representation | Naive | KMP | BMH |
| -------- | -------------- | ----: | --: | --: |
| Arabic   | Bytes          |    14 |  14 |  13 |
| Arabic   | Unicode        |     8 |   8 |   7 |
| English  | Bytes          |    77 |  77 |  19 |
| English  | Unicode        |    77 |  77 |  19 |

### 4.3 Aho-Corasick Results

Aho-Corasick was tested separately using three patterns per language.

| Language | Representation | Matches | Reported Comparisons |
| -------- | -------------- | ------: | -------------------: |
| Arabic   | UTF-8 Bytes    |       3 |                  554 |
| Arabic   | Unicode        |       3 |                  266 |
| English  | UTF-8 Bytes    |       3 |                  297 |
| English  | Unicode        |       3 |                  297 |

These results are reported separately because Aho-Corasick searches for multiple patterns, whereas the benchmark above evaluates single-pattern search.

## 5. Discussion

The preliminary measurements show that Naive String Matching achieved the lowest execution time among the manually implemented single-pattern algorithms in these small test cases.

BMH performed fewer comparisons in several cases, especially for English text. However, its measured execution time was higher in this implementation. This illustrates that comparison counts alone do not determine total execution time.

The C++ standard library baseline achieved competitive results. Its implementation details and optimizations are outside the scope of this project.

For Arabic text, the number of comparisons differed between byte and Unicode representations. This is expected because a single Arabic Unicode code point may occupy multiple UTF-8 bytes.

The Aho-Corasick experiment also showed different reported transition-check counts between byte and Unicode processing for the Arabic input.

## 6. Limitations

The current experiment has important limitations:

1. The input files are very small and manually prepared.
2. The results do not represent large-scale Arabic or English corpora.
3. The measured execution times are extremely small and may be affected by timer resolution and measurement overhead.
4. Preprocessing costs are included in the manually implemented KMP and BMH search calls, while the algorithms do not all have identical preprocessing requirements.
5. Aho-Corasick was evaluated separately from the single-pattern benchmark.
6. No statistical significance test or large-scale scaling experiment has been performed.
7. The UTF-8 decoding implementation is intended for the project experiment and is not a complete production-grade Unicode validation library.

## 7. Conclusion

This project implemented and tested several exact string matching algorithms using Arabic and English text under UTF-8 byte and Unicode code-point representations.

The preliminary results show that algorithm performance depends on both the input representation and implementation details. They also demonstrate that reducing the number of comparisons does not necessarily reduce measured execution time.

The current findings are limited to small demonstration inputs. Larger datasets, more diverse patterns, repeated independent experiments, and statistical analysis are required before drawing general conclusions about Arabic and English string matching performance.

## 8. References

[1] A. V. Aho and M. J. Corasick, "Efficient String Matching: An Aid to Bibliographic Search," Communications of the ACM, vol. 18, no. 6, pp. 333–340, 1975. DOI: 10.1145/360825.360855.

[2] D. E. Knuth, J. H. Morris, and V. R. Pratt, "Fast Pattern Matching in Strings," SIAM Journal on Computing, vol. 6, no. 2, pp. 323–350, 1977. DOI: 10.1137/0206024.

[3] R. S. Boyer and J. S. Moore, "A Fast String Searching Algorithm," Communications of the ACM, vol. 20, no. 10, pp. 762–772, 1977. DOI: 10.1145/359842.359859.

[4] R. N. Horspool, "Practical Fast Searching in Strings," Software: Practice and Experience, vol. 10, no. 6, pp. 501–506, 1980. DOI: 10.1002/spe.4380100608.

[5] D. M. Sunday, "A Very Fast Substring Search Algorithm," Communications of the ACM, vol. 33, no. 8, pp. 132–142, 1990. DOI: 10.1145/79173.79184.

[6] R. K. Pandey and S. Taruna, "Prevalent Exact String-Matching Algorithms in Natural Language Processing: A Review," Journal of Physics: Conference Series, vol. 1854, 012042, 2021. DOI: 10.1088/1742-6596/1854/1/012042.

[7] A. Zuiev, "Exact Pattern Matching. Current Achievements and Research," 2023. DOI: 10.17721/1812-5409.2023/1.11.

[8] M. Crochemore, C. Hancart, and T. Lecroq, Algorithms on Strings, Cambridge University Press, 2007. DOI: 10.1017/CBO9780511546853.

## 9. AI Usage Statement

AI-based assistance was used to support code explanation, project organization, and language editing. The implementations and experimental results were reviewed and executed by the project author.
