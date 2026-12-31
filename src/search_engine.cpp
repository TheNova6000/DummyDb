#include <bits/stdc++.h>
using namespace std;

// lowercase, and turn anything that is not a letter or digit into a space
string normalisation(string s) {
    for (char& letter : s) {
        unsigned char c = static_cast<unsigned char>(letter);
        letter = isalnum(c) ? static_cast<char>(tolower(c)) : ' ';
    }
    return s;
}

vector<string> tokenise(string s) {
    s = normalisation(s);
    vector<string> tokens;
    size_t start = 0;

    for (size_t i = 0; i < s.length(); ++i) {
        if (s[i] == ' ') {
            // Only add if there's an actual word (avoids empty tokens on multiple spaces)
            if (i > start) {
                tokens.push_back(s.substr(start, i - start));
            }
            start = i + 1;
        }
    }
    // Grab the final word after the last space
    if (start < s.length()) {
        tokens.push_back(s.substr(start));
    }

    return tokens;
}

struct Document {
    int id;
    string title;
    string content;

    vector<string> titleTokens;
    vector<string> contentTokens;

    Document(int i, string t, string c) {
        id = i;
        title = t;
        content = c;

        titleTokens = tokenise(title);
        contentTokens = tokenise(content);
    }
};

struct Posting {
    int documentID;
    int titleFrequency = 0;
    int contentFrequency = 0;
    vector<int> titlePositions;
    vector<int> contentPositions;
};

struct InvertedIndex {
    unordered_map<string, vector<Posting>> terms;

    // Add one document to the index
    void AddDocument(const Document& d) {
        for (size_t i = 0; i < d.titleTokens.size(); i++) {
            Posting& p = postingFor(d.titleTokens[i], d.id);
            p.titleFrequency++;
            p.titlePositions.push_back(i);
        }
        for (size_t i = 0; i < d.contentTokens.size(); i++) {
            Posting& p = postingFor(d.contentTokens[i], d.id);
            p.contentFrequency++;
            p.contentPositions.push_back(i);
        }
    }

    // the document being added is always the last posting, so only check that one
    Posting& postingFor(const string& term, int documentID) {
        vector<Posting>& list = terms[term];
        if (list.empty() || list.back().documentID != documentID) {
            Posting p;
            p.documentID = documentID;
            list.push_back(p);
        }
        return list.back();
    }

    void RemoveDocument(int documentID) {
        for (auto it = terms.begin(); it != terms.end(); ) {
    
            vector<Posting>& postings = it->second;
    
            // Find and remove the posting belonging to this document
            for (auto p = postings.begin(); p != postings.end(); ++p) {
    
                if (p->documentID == documentID) {
                    postings.erase(p);
                    break;
                }
            }
    
            // If no documents contain this term anymore, remove the term
            if (postings.empty()) {
                it = terms.erase(it);
            } else {
                ++it;
            }
            }
        }

    // Build index from an existing collection
    void InitialiseIndex(const vector<Document>& collection) {
        terms.clear();

        for (const Document& d : collection) {
            AddDocument(d);
        }
    }
    
    void DisplayIndex() const {
        for (const auto& entry : terms) {
    
            cout << "\nTerm: " << entry.first << endl;
    
            for (const Posting& p : entry.second) {
                cout << "  Document ID: " << p.documentID << endl;
                cout << "  Title Frequency: " << p.titleFrequency << endl;
                cout << "  Content Frequency: " << p.contentFrequency << endl;
                cout << "  Title Positions: ";
                for (int pos : p.titlePositions) {
                    cout << pos << " ";
                }
                cout << "\n  Content Positions: ";
                for (int pos : p.contentPositions) {
                    cout << pos << " ";
                }
                cout << "\n";
            }
        }
    }
    
    vector<Posting> searchTerm(string term) const {
        term = normalisation(term);
        auto term_in_terms = terms.find(term);
        if (term_in_terms != terms.end()) {
            return term_in_terms->second;
        }
        return {};
    }
};

// score: every match counts 1, a match in the title counts 2
int scoreDocument(const vector<Posting>& postings) {
    int score = 0;
    for (const Posting& p : postings) {
        score += 2 * p.titleFrequency + p.contentFrequency;
    }
    return score;
}

class DocumentCollection {
private:
    vector<Document> collection;
    InvertedIndex invertedIndex;

public:
    void displayIndex() const {
        invertedIndex.DisplayIndex();
    }
    
    vector<int> search(string query) const {
        vector<string> words = tokenise(query);
    
        // postings for each word
        vector<vector<Posting>> searched_postings;
        for (const string& word : words) {
            searched_postings.push_back(invertedIndex.searchTerm(word));
        }
    
        // group them by document
        map<int, vector<Posting>> docs;
        for (const vector<Posting>& list : searched_postings) {
            for (const Posting& p : list) {
                docs[p.documentID].push_back(p);
            }
        }
    
        // AND: keep documents that have every word, and score them
        vector<pair<int, int>> ranked;   // (score, document ID)
        for (const auto& entry : docs) {
            if (entry.second.size() == words.size()) {
                ranked.push_back({scoreDocument(entry.second), entry.first});
            }
        }

        // highest score first
        sort(ranked.rbegin(), ranked.rend());

        vector<int> ids;
        for (const auto& r : ranked) {
            ids.push_back(r.second);
        }

        return ids;
    }

    // Add a document
    void addDocument(const Document& d) {
        collection.push_back(d);
        invertedIndex.AddDocument(d);
        
    }

    // Display one document
    void displayDocument(const Document& d) const {
        cout << "ID: " << d.id << '\n';
        cout << "Title: " << d.title << '\n';
        cout << "Content: " << d.content << '\n';
        cout << "----------------------\n";
        cout << "Title Tokens : ";
        for(string i:d.titleTokens){
            cout << i << ",";
        }
        cout << endl;
        cout << "content Tokens : ";
        for(string j:d.contentTokens){
            cout<< j << ",";
        }
        cout << endl;
        
    }

    // Display all documents
    void displayAll() const {
        for (const Document& d : collection) {
            displayDocument(d);
        }
    }

    // Display document using ID
    void displayById(int id) const {
        for (const Document& d : collection) {
            if (d.id == id) {
                displayDocument(d);
                return;
            }
        }
        cout << "Document not found.\n";
    }

    // Update document
    void updateDocument(int id, string newTitle, string newContent) {
        for (Document& d : collection) {
            if (d.id == id) {
                invertedIndex.RemoveDocument(id);
                d.title = newTitle;
                d.content = newContent;
                d.titleTokens = tokenise(newTitle);
                d.contentTokens = tokenise(newContent);
                invertedIndex.AddDocument(d);
                return;
            }
        }
        cout << "Document not found.\n";
    }

    // Delete document
    void deleteDocument(int id) {
        for (auto it = collection.begin(); it != collection.end(); it++) {
            if (it->id == id) {
                invertedIndex.RemoveDocument(id);
                collection.erase(it);
                return;
            }
        }
        cout << "Document not found.\n";
    }
};

int main() {
    DocumentCollection collection;

    // sample documents so there is something to search
    collection.addDocument({1, "Artificial Intelligence",
        "AI studies intelligent machines."});
    collection.addDocument({2, "Linear Algebra",
        "Vectors and matrices."});
    collection.addDocument({3, "Search Engines",
        "Systems that retrieve relevant information."});

    int nextId = 4;
    string choice;

    while (true) {
        cout << "\n1. Add document\n2. Search\n3. Show all\n0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0") break;

        if (choice == "1") {
            string title, content;
            cout << "Title: ";
            getline(cin, title);
            cout << "Content (one line): ";
            getline(cin, content);

            collection.addDocument({nextId, title, content});
            cout << "Added with ID " << nextId << '\n';
            nextId++;
        } else if (choice == "2") {
            string query;
            cout << "Search: ";
            getline(cin, query);

            vector<int> results = collection.search(query);
            if (results.empty()) {
                cout << "No documents found.\n";
            }
            for (int id : results) {
                collection.displayById(id);
            }
        } else if (choice == "3") {
            collection.displayAll();
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
