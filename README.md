# DummyDb

An in-memory document search engine built on an inverted index, written in C++.

Coursework project for Advanced Data Structures (C++), B.Tech Year 2, Term 2, Aurora University, 2026-27.

## What it does

- Stores documents with an id, a title and content
- Builds an inverted index: each word maps to the documents that contain it, with counts and positions
- Searches for documents that contain all the query words
- Ranks them by score: 2 x title matches + content matches
- Supports add, update, delete and display (the menu offers add, search and show all)

## Run it

    g++ -std=c++17 -O2 src/search_engine.cpp -o dummydb
    ./dummydb

## Tests and benchmarks

    g++ -std=c++17 tests/tests.cpp -o tests_run && ./tests_run
    g++ -std=c++17 -O2 benchmarks/exp.cpp -o exp && ./exp
    g++ -std=c++17 -O2 benchmarks/steps.cpp -o steps && ./steps

## Results

20,000 synthetic documents. Times are in milliseconds and will differ on another computer.

| Query | Normal search | Loop over split words | Inverted index |
|---|---|---|---|
| Rare word | 93.3 | 6.21 | 0.0003 |
| Medium word | 94.0 | 7.39 | 0.45 |
| Common word | 96.2 | 9.22 | 9.01 |
| Five common words | 115.8 | 28.8 | 34.2 |

![Time and steps per search](results/time_and_steps.png)

The index examines far fewer items and is much faster for words that are not in most documents. For very common words there is little to skip, and it can be slower than a loop over split words.

Checking only the last posting while adding a document cut index building from 12.62 s to 0.275 s.

## Limitations

Nothing is saved to disk, matching is on exact words, word order is ignored in ranking, and only English letters and digits are kept.

## Folders

- `src` the program
- `tests` 11 functional tests
- `benchmarks` timing and step counting programs
- `results` measurements and charts
- `docs` project report

## Use of AI

The team wrote the indexing and document management code. An AI assistant (Claude) wrote the search, scoring, menu and index-building fix, ran the tests and benchmarks, drew the charts and drafted the report.
