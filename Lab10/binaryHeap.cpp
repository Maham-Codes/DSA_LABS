#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 
using namespace std;


// part 1: simple int min-heap

class IntMinHeap {
private:
    int *arr;         // 1-indexed array
    int capacity;
    int n;            //curr size

    void swapInts(int &a, int &b) { int t = a; a = b; b = t; }

    void heapify_up(int idx) {
        while (idx > 1) {
            int p = idx / 2;
            if (arr[idx] < arr[p]) {
                swapInts(arr[idx], arr[p]);
                idx = p;
            } else break;
        }
    }

    void heapify_down(int idx) {
        while (true) {
            int l = 2*idx, r = 2*idx + 1, smallest = idx;
            if (l <= n && arr[l] < arr[smallest]) smallest = l;
            if (r <= n && arr[r] < arr[smallest]) smallest = r;
            if (smallest != idx) {
                swapInts(arr[idx], arr[smallest]);
                idx = smallest;
            } else break;
        }
    }

public:
    IntMinHeap(int cap=256) {
        capacity = (cap < 4 ? 4 : cap);
        arr = new int[capacity + 1]; // 1-indexed
        n = 0;
    }
    ~IntMinHeap(){ delete[] arr; }

    bool isEmpty() const { return n == 0; }
    int size() const { return n; }

    // inserting value, error if overflowww
    void push(int val) {
        if (n >= capacity) {
            cout << "heap overflow: cannot push " << val << "\n";
            return;
        }
        n++;
        arr[n] = val;
        heapify_up(n);
    }

    //getting min
    int top() const {
        if (isEmpty()) { cout << "heap empty\n"; return -1; }
        return arr[1];
    }

    //removing min
    void pop() {
        if (isEmpty()) { cout << "heap empty\n"; return; }
        if (n == 1) { n = 0; return; }
        arr[1] = arr[n];
        n--;
        heapify_down(1);
    }

    //building heap from array (length m)
    void buildFromArray(const int *data, int m) {
        if (m > capacity) {
            cout << "build: input too large, trimming\n";
            m = capacity;
        }
        for (int i = 0; i < m; ++i) arr[i+1] = data[i];
        n = m;
        for (int i = n/2; i >= 1; --i) heapify_down(i);
    }

    int height() const {
        if (n == 0) return -1;
        int h = 0;
        int nodes = 1;
        while ((1 << (h+1)) - 1 <= n) ++h;
        return h;
    }

    void printLevelOrder() const {
        if (n == 0) { cout << "(heap empty)\n"; return; }
        cout << "heap level order:\n";
        int levelStart = 1;
        while (levelStart <= n) {
            int levelEnd = min(n, levelStart*2 - 1);
            for (int i = levelStart; i <= levelEnd; ++i) cout << arr[i] << " ";
            cout << "\n";
            levelStart *= 2;
        }
    }
};



 //  part 2: huffman coding
struct HNode {
    char ch;      // valid for leaves
    int freq;
    HNode *left, *right;
    HNode(char c, int f) { ch = c; freq = f; left = right = nullptr; }
    HNode(int f, HNode* l, HNode* r) { ch = 0; freq = f; left = l; right = r; }
};

//min-heap specialized for HNode* (fixed-size)
class HNodeMinHeap {
private:
    HNode **arr;    // 1-indexed array of pointers
    int capacity;
    int n;

    void swapPtr(HNode* &a, HNode* &b) { HNode* t = a; a = b; b = t; }

    void heapify_up(int idx) {
        while (idx > 1) {
            int p = idx/2;
            if (arr[idx]->freq < arr[p]->freq) {
                swapPtr(arr[idx], arr[p]);
                idx = p;
            } else break;
        }
    }

    void heapify_down(int idx) {
        while (true) {
            int l = 2*idx, r = 2*idx + 1, smallest = idx;
            if (l <= n && arr[l]->freq < arr[smallest]->freq) smallest = l;
            if (r <= n && arr[r]->freq < arr[smallest]->freq) smallest = r;
            if (smallest != idx) {
                swapPtr(arr[idx], arr[smallest]);
                idx = smallest;
            } else break;
        }
    }

public:
    HNodeMinHeap(int cap=512) {
        capacity = (cap < 8 ? 8 : cap);
        arr = new HNode*[capacity + 1];
        n = 0;
    }
    ~HNodeMinHeap() { delete[] arr; }

    bool isEmpty() const { return n == 0; }
    int size() const { return n; }

    void push(HNode* node) {
        if (n >= capacity) {
            cout << "hnodeheap overflow\n";
            return;
        }
        n++;
        arr[n] = node;
        heapify_up(n);
    }

    HNode* top() const {
        if (isEmpty()) return nullptr;
        return arr[1];
    }

    HNode* pop() {
        if (isEmpty()) return nullptr;
        HNode* ret = arr[1];
        if (n == 1) { n = 0; return ret; }
        arr[1] = arr[n];
        n--;
        heapify_down(1);
        return ret;
    }

    // building from array of pointers
    void buildFromArray(HNode** nodes, int m) {
        if (m > capacity) m = capacity;
        for (int i = 0; i < m; ++i) arr[i+1] = nodes[i];
        n = m;
        for (int i = n/2; i >= 1; --i) heapify_down(i);
    }
};

//utility:finding index of char in vector chars, return -1 if not found
int findCharIndex(const vector<char>& chars, char c) {
    for (int i = 0; i < (int)chars.size(); ++i) if (chars[i] == c) return i;
    return -1;
}
//generating codes by dfs, store into vectors aligned with chars vector
void generateCodesDFS(HNode* node, vector<char>& chars, vector<string>& codes, string cur) {
    if (!node) return;
    if (!node->left && !node->right) {
        //leaf:finding index for node->ch
        int idx = findCharIndex(chars, node->ch);
        if (idx >= 0) codes[idx] = (cur.empty() ? string("0") : cur);
        return;
    }
    generateCodesDFS(node->left, chars, codes, cur + "0");
    generateCodesDFS(node->right, chars, codes, cur + "1");
}

//encoding using linear search in chars->codes vectors
string encodeStringUsingVectors(const string &s, const vector<char>& chars, const vector<string>& codes) {
    string out;
    out.reserve(s.size() * 3);
    for (char c : s) {
        int idx = findCharIndex(chars, c);
        if (idx >= 0) out += codes[idx];
        else {
            //shouldnot happen if chars were collected from string
            cout << "warning: char not found in codes: " << c << "\n";
        }
    }
    return out;
}

//decoding by walking tree
string decodeBitString(const string &bits, HNode* root) {
    string out;
    if (!root) return out;
    //if only one leaf in tree
    if (!root->left && !root->right) {
        //every code corresponds to that single char
        int count = (int)bits.size();
        out.assign(count, root->ch);
        return out;
    }
    HNode* cur = root;
    for (char b : bits) {
        if (b == '0') cur = cur->left;
        else cur = cur->right;
        if (!cur->left && !cur->right) {
            out.push_back(cur->ch);
            cur = root;
        }
    }
    return out;
}

// freeee treeee memory
void freeHuffmanTree(HNode* node) {
    if (!node) return;
    freeHuffmanTree(node->left);
    freeHuffmanTree(node->right);
    delete node;
}

// computing orig bits and encoded bits
void computeStatsVectors(const vector<int>& freqs, const vector<string>& codes, int &origBits, int &encodedBits) {
    int totalChars = 0;
    origBits = encodedBits = 0;
    for (int f : freqs) totalChars += f;
    origBits = totalChars * 8;
    for (int i = 0; i < (int)freqs.size(); ++i) {
        encodedBits += freqs[i] * (int)codes[i].size();
    }
}

//main
int main() {
    //min heap
    cout << "min-heap\n\n";
    IntMinHeap heap(64);
    int sample[] = {7,3,9,1,6,8,2};
    heap.buildFromArray(sample, 7);

    heap.printLevelOrder();
    cout << "size = " << heap.size() << ", height = " << heap.height() << "\n";
    cout << "top  = " << heap.top() << "\n";

    cout << "\npopping two elements...\n";
    heap.pop(); 
    heap.printLevelOrder();
    heap.pop(); 
    heap.printLevelOrder();

    cout << "\npush 0 and 4...\n";
    heap.push(0); 
    heap.printLevelOrder();
    heap.push(4); 
    heap.printLevelOrder();

    cout << "\nbuild new heap from [5,4,3,2,1]\n";
    int arr2[] = {5,4,3,2,1};
    heap.buildFromArray(arr2, 5);
    heap.printLevelOrder();



    //huffman coding
    cout << "\n\nhuffman coding\n\n";

    string text = "hello world";
    cout << "original text: \"" << text << "\"\n";

    //gathering unique characters+frequencies
    vector<char> chars;
    vector<int> freqs;

    for (char c : text) {
        int idx = findCharIndex(chars, c);
        if (idx >= 0)
            freqs[idx]++;
        else {
            chars.push_back(c);
            freqs.push_back(1);
        }
    }

    cout << "\nfrequencies:\n";
    for (int i = 0; i < (int)chars.size(); i++) {
        cout << "'" << chars[i] << "' : " << freqs[i] << "\n";
    }

    //creating hufffman leaf nodes
    int m = chars.size();
    HNode **nodes = new HNode*[m];
    for (int i = 0; i < m; i++)
        nodes[i] = new HNode(chars[i], freqs[i]);

    //building huffman tree using our pointer-heap
    HNodeMinHeap hheap(2*m + 5);
    hheap.buildFromArray(nodes, m);

    while (hheap.size() > 1) {
        HNode* a = hheap.pop();
        HNode* b = hheap.pop();
        HNode* parent = new HNode(a->freq + b->freq, a, b);
        hheap.push(parent);
    }

    HNode* root = hheap.top();  //final Hufffman root

    vector<string> codes(m, "");
    generateCodesDFS(root, chars, codes, "");

    cout << "\nhuffman codes:\n";
    for (int i = 0; i < m; i++) {
        cout << "'" << chars[i] << "' -> " << codes[i] << "\n";
    }

    // encoding
    string encoded = encodeStringUsingVectors(text, chars, codes);
    cout << "\nencoded bits:\n" << encoded << "\n";

    // decoding
    string decoded = decodeBitString(encoded, root);
    cout << "\ndecoded text: \"" << decoded << "\"\n";

    // compressssion stats
    int origBits, encBits;
    computeStatsVectors(freqs, codes, origBits, encBits);

    cout << "\noriginal bits = " << origBits << "\n";
    cout << "encoded bits  = " << encBits << "\n";

    double ratio = (origBits > 0) ? (double)encBits / origBits : 0.0;
    cout << "compression ratio = " << fixed << setprecision(4) << ratio << "\n";

    delete[] nodes;
    freeHuffmanTree(root);

    system("pause");
    return 0;
}
