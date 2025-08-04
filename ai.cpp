#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

map<string, string> memory;

string toLowerCase(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void loadMemory() {
    ifstream file("chatbot_memory.txt");
    string question, answer;
    while (getline(file, question) && getline(file, answer)) {
        memory[toLowerCase(question)] = answer;
    }
    file.close();
}

void saveMemory() {
    ofstream file("chatbot_memory.txt");
    for (auto &entry : memory) {
        file << entry.first << "\n" << entry.second << "\n";
    }
    file.close();
}

string getResponse(string input) {
    input = toLowerCase(input);
    if (memory.find(input) != memory.end()) {
        return memory[input];
    }
    return "";
}

int main() {
    cout << "🤖 Smart Chatbot (Offline)\nType 'bye' to exit.\n\n";

    loadMemory();

    string userInput;
    while (true) {
        cout << "You: ";
        getline(cin, userInput);

        if (toLowerCase(userInput) == "bye") break;

        string reply = getResponse(userInput);
        if (reply != "") {
            cout << "Bot: " << reply << "\n";
        } else {
            cout << "Bot: I don't know. Can you teach me the answer?\nYou: ";
            string newAnswer;
            getline(cin, newAnswer);
            memory[toLowerCase(userInput)] = newAnswer;
            cout << "Bot: Thanks! I learned something new.\n";
        }
    }

    saveMemory();
    cout << "Bot: Goodbye!\n";
    return 0;
}
