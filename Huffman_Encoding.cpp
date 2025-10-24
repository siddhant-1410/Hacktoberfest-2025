#include <iostream>
#include<queue>
#include<map>
#include<unordered_map>
#include<string>
using namespace std;

// Node structure for Huffman Tree
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Compare structure for priority queue
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq; // Min-heap based on frequency
    }
};

// Recursive function to generate Huffman codes
void generateCodes(Node* root, string code, unordered_map<char, string> &huffmanCode) {
    if (!root) return;

    // If this node is a leaf, store the code
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = code;
    }

    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}

// Main function to perform Huffman Encoding
void huffmanEncoding(string text) {
    if (text.empty()) {
        cout << "Input string is empty!" << endl;
        return;
    }

    // Step 1: Count frequency of each character
    unordered_map<char, int> freq;
    for (char ch : text) freq[ch]++;

    // Step 2: Create a priority queue (min-heap)
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto pair : freq) {
        pq.push(new Node(pair.first, pair.second));
    }

    // Step 3: Build the Huffman Tree
    while (pq.size() > 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();
        Node *merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }

    Node* root = pq.top();

    // Step 4: Generate Huffman Codes
    unordered_map<char, string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    // Step 5: Print Huffman Codes
    cout << "Character | Frequency | Huffman Code\n";
    cout << "-------------------------------------\n";
    for (auto pair : freq) {
        cout << "    " << pair.first << "      |     " << pair.second << "      |   " << huffmanCode[pair.first] << "\n";
    }

    // Step 6: Encode the text
    string encoded = "";
    for (char ch : text)
        encoded += huffmanCode[ch];

    cout << "\nEncoded string:\n" << encoded << endl;
}

// Driver code
int main() {
    string text;
    cout << "Enter text to encode: ";
    getline(cin, text);

    huffmanEncoding(text);

    return 0;
}
