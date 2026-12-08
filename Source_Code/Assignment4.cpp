// DSA Assignment 4 - Hashing, Trees and Graph Algorithms
// Student: Sami Ur Rehman | Roll No: F24-0942
// No STL containers used - only <string>, <iostream>, <iomanip>, <ctime>.

#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "Sami Ur Rehman";
const string ROLL_NUMBER  = "F24-0942";
const int RR    = 42;
const int M     = 11 + (RR % 5);     // hash table size = 13
const int START = RR % 7;            // 0
const int DEST  = (RR + 3) % 7;      // 3

// ===============================================================
// LOOK AND FEEL HELPERS (plain ASCII, prints nicely on paper)
// ===============================================================
const int BW = 62;               // inner width of the boxes

string rep(char c, int n) {
    string s;
    for (int i = 0; i < n; i++) s += c;
    return s;
}
string fit(const string& s, int w) {             // pad on the right / cut if too long
    if ((int)s.size() >= w) return s.substr(0, w);
    return s + rep(' ', w - (int)s.size());
}
string middle(const string& s, int w) {          // centre text
    if ((int)s.size() >= w) return s.substr(0, w);
    int left = (w - (int)s.size()) / 2;
    return rep(' ', left) + s + rep(' ', w - (int)s.size() - left);
}
string km(double d) {                            // 4.5 -> "4.5"
    int tenths = (int)(d * 10 + 0.5);
    return to_string(tenths / 10) + "." + to_string(tenths % 10);
}
void boxEdge(char c) { cout << "+" << rep(c, BW) << "+\n"; }
void boxText(const string& s) { cout << "|  " << fit(s, BW - 2) << "|\n"; }
void boxCenter(const string& s) { cout << "|" << middle(s, BW) << "|\n"; }

void title(const string& t) {
    cout << "\n";
    boxEdge('=');
    boxCenter(t);
    boxEdge('=');
}
void step(const string& t)  { cout << "\n  >> " << t << "\n"; }
void good(const string& t)  { cout << "  [+] " << t << "\n"; }
void gone(const string& t)  { cout << "  [-] " << t << "\n"; }
void note(const string& t)  { cout << "  [i] " << t << "\n"; }
void warn(const string& t)  { cout << "  [!] " << t << "\n"; }

void waitEnter() {
    string tmp;
    cout << "\n  Press ENTER to continue... ";
    getline(cin, tmp);
}

void kvEdge() { cout << "  +" << rep('-', 10) << "+" << rep('-', 44) << "+\n"; }
void kvRow(const string& k, const string& v) {
    cout << "  | " << fit(k, 8) << " | " << fit(v, 42) << " |\n";
}

// ---------------------------------------------------------------
// Banner (date and time come from the system clock)
// ---------------------------------------------------------------
void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char dateBuf[40], timeBuf[40];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", lt);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", lt);

    cout << "\n";
    boxEdge('=');
    boxCenter("DATA STRUCTURES AND ALGORITHMS");
    boxCenter("ASSIGNMENT 4");
    boxEdge('-');
    boxText(string("Student Name : ") + STUDENT_NAME);
    boxText(string("Roll Number  : ") + ROLL_NUMBER);
    boxText(string("Date         : ") + dateBuf);
    boxText(string("Time         : ") + timeBuf);
    boxEdge('=');
}

// ===============================================================
// PART 1: HASHING
// ===============================================================
// NOTE: these are sample places. Replace them with real places from
// YOUR town (keep exactly 10, all different, one must be "Home of ...").
const int KEY_COUNT = 10;
const string KEYS[KEY_COUNT] = {
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Haripur Bus Stand",
    "Haripur Main Bazaar",
    "Haripur Railway Station",
    "The World of Children College",
    "The World of Children School",
    "Khanpur Dam",
    "Haripur Public Library",
    "Home of Sami Ur Rehman"
};

int asciiSum(const string& s) {
    int sum = 0;
    for (size_t i = 0; i < s.size(); i++) sum += (unsigned char)s[i];
    return sum;
}
int hashFn(const string& key) {
    return (asciiSum(key) + RR) % M;
}

void showHashCalculations() {
    note("m = 11 + (" + to_string(RR) + " mod 5) = " + to_string(M));
    note("h(key) = (ASCII Sum + " + to_string(RR) + ") mod " + to_string(M));
    string line = "  +" + rep('-', 4) + "+" + rep('-', 32) + "+" + rep('-', 7) + "+" + rep('-', 20) + "+" + rep('-', 7) + "+\n";
    cout << "\n" << line;
    cout << "  | " << fit("#", 2) << " | " << fit("Key", 30) << " | " << fit("ASCII", 5) << " | "
         << fit("Calculation", 18) << " | " << fit("Index", 5) << " |\n" << line;
    for (int i = 0; i < KEY_COUNT; i++) {
        int s = asciiSum(KEYS[i]);
        string calc = "(" + to_string(s) + "+" + to_string(RR) + ") mod " + to_string(M);
        cout << "  | " << fit(to_string(i + 1), 2) << " | " << fit(KEYS[i], 30) << " | "
             << fit(to_string(s), 5) << " | " << fit(calc, 18) << " | "
             << fit(to_string(hashFn(KEYS[i])), 5) << " |\n";
    }
    cout << line;
}

// ---------------- Separate chaining ----------------
struct HNode {
    string key;
    HNode* next;
};

class ChainTable {
    HNode* table[M];
    int count;
    int collisions;
public:
    ChainTable() : count(0), collisions(0) {
        for (int i = 0; i < M; i++) table[i] = nullptr;
    }
    ~ChainTable() {
        for (int i = 0; i < M; i++) {
            HNode* p = table[i];
            while (p) { HNode* t = p; p = p->next; delete t; }
        }
    }
    int getCollisions() const { return collisions; }

    void insert(const string& key) {
        int idx = hashFn(key);
        HNode* n = new HNode;
        n->key = key;
        n->next = nullptr;
        if (table[idx] == nullptr) {
            table[idx] = n;
            good("\"" + key + "\"  ->  index " + to_string(idx));
        } else {
            HNode* p = table[idx];
            while (p->next) p = p->next;
            p->next = n;
            collisions++;
            warn("\"" + key + "\"  ->  index " + to_string(idx) + "   COLLISION! added to the chain");
        }
        count++;
    }
    bool search(const string& key) const {
        int idx = hashFn(key);
        int steps = 0;
        for (HNode* p = table[idx]; p; p = p->next) {
            steps++;
            if (p->key == key) {
                good("FOUND  \"" + key + "\"  at index " + to_string(idx) + ", chain position " + to_string(steps));
                return true;
            }
        }
        warn("NOT FOUND  \"" + key + "\"  (checked index " + to_string(idx) + ")");
        return false;
    }
    bool remove(const string& key) {
        int idx = hashFn(key);
        HNode* prev = nullptr;
        for (HNode* p = table[idx]; p; prev = p, p = p->next) {
            if (p->key == key) {
                if (prev) prev->next = p->next;
                else table[idx] = p->next;
                delete p;
                count--;
                gone("Deleted  \"" + key + "\"  from index " + to_string(idx));
                return true;
            }
        }
        warn("Cannot delete, \"" + key + "\" not found");
        return false;
    }
    void display() const {
        string line = "  +" + rep('-', 7) + "+" + rep('-', 5) + "+" + rep('-', 32) + "+" + rep('-', 24) + "+\n";
        cout << line;
        cout << "  | " << fit("Index", 5) << " | " << fit("Pos", 3) << " | " << fit("Key", 30) << " | "
             << fit("Note", 22) << " |\n" << line;
        for (int i = 0; i < M; i++) {
            if (table[i] == nullptr) {
                cout << "  | " << fit(to_string(i), 5) << " | " << fit("-", 3) << " | " << fit("NULL", 30)
                     << " | " << fit("", 22) << " |\n";
                continue;
            }
            int len = 0;
            for (HNode* p = table[i]; p; p = p->next) len++;
            int pos = 0;
            for (HNode* p = table[i]; p; p = p->next) {
                pos++;
                string note = "";
                if (len > 1 && pos == 1) note = "chain of " + to_string(len) + " keys";
                if (pos > 1) note = "<-- COLLISION";
                cout << "  | " << fit(pos == 1 ? to_string(i) : "", 5) << " | " << fit(to_string(pos), 3)
                     << " | " << fit(p->key, 30) << " | " << fit(note, 22) << " |\n";
            }
        }
        cout << line;
    }
    void loadFactor() const {
        cout << "  [i] Load Factor = " << count << " / " << M << " = "
             << fixed << setprecision(3) << (double)count / M << "\n";
    }
};

// ---------------- Linear probing ----------------
class ProbeTable {
    string table[M];
    int home[M];
    bool used[M];
    int count;
    int collisions;
public:
    ProbeTable() : count(0), collisions(0) {
        for (int i = 0; i < M; i++) { used[i] = false; home[i] = -1; }
    }
    int getCollisions() const { return collisions; }

    void insert(const string& key) {
        int h = hashFn(key);
        int idx = h;
        int probes = 0;
        while (used[idx]) {
            collisions++;
            probes++;
            warn("collision at index " + to_string(idx) + " (taken by \"" + table[idx] + "\") -> probe next");
            idx = (idx + 1) % M;
            if (probes >= M) { warn("Table full!"); return; }
        }
        table[idx] = key;
        home[idx] = h;
        used[idx] = true;
        count++;
        string msg = "\"" + key + "\"  home " + to_string(h) + "  ->  placed at index " + to_string(idx);
        good(msg);
    }
    void display() const {
        string line = "  +" + rep('-', 7) + "+" + rep('-', 32) + "+" + rep('-', 6) + "+" + rep('-', 24) + "+\n";
        cout << line;
        cout << "  | " << fit("Index", 5) << " | " << fit("Key", 30) << " | " << fit("Home", 4) << " | "
             << fit("Note", 22) << " |\n" << line;
        for (int i = 0; i < M; i++) {
            if (!used[i]) {
                cout << "  | " << fit(to_string(i), 5) << " | " << fit("(empty)", 30) << " | "
                     << fit("-", 4) << " | " << fit("", 22) << " |\n";
            } else {
                string n = (home[i] != i) ? "probed (home was " + to_string(home[i]) + ")" : "";
                cout << "  | " << fit(to_string(i), 5) << " | " << fit(table[i], 30) << " | "
                     << fit(to_string(home[i]), 4) << " | " << fit(n, 22) << " |\n";
            }
        }
        cout << line;
    }
};

void part1() {
    title("PART 1  |  HASH TABLE  (CHAINING AND LINEAR PROBING)");
    step("Hash table size and hash index of every key");
    showHashCalculations();

    cout << "\n";
    boxEdge('-');
    boxCenter("B. SEPARATE CHAINING");
    boxEdge('-');
    ChainTable ct;
    step("Inserting all 10 keys");
    for (int i = 0; i < KEY_COUNT; i++) ct.insert(KEYS[i]);
    step("Complete hash table (chaining)");
    ct.display();
    note("Total insertion collisions (chaining) = " + to_string(ct.getCollisions()));

    step("Search for an existing key");
    ct.search("Haripur Bus Stand");
    step("Search for a key that does NOT exist");
    ct.search("Haripur Cricket Ground");

    step("Delete an existing key");
    ct.remove("Haripur Main Bazaar");
    step("Updated hash table");
    ct.display();
    ct.loadFactor();

    cout << "\n";
    boxEdge('-');
    boxCenter("C. LINEAR PROBING");
    boxEdge('-');
    ProbeTable pt;
    step("Inserting all 10 keys");
    for (int i = 0; i < KEY_COUNT; i++) pt.insert(KEYS[i]);
    step("Complete hash table (linear probing)");
    pt.display();

    step("Collision comparison");
    kvEdge();
    kvRow("Chaining", to_string(ct.getCollisions()) + " collisions");
    kvRow("Probing", to_string(pt.getCollisions()) + " collisions");
    kvEdge();
    note("Collision = an insertion met an occupied position and had to chain/probe.");
    if (ct.getCollisions() < pt.getCollisions())
        note("Chaining gave fewer collisions for this data.");
    else if (ct.getCollisions() > pt.getCollisions())
        note("Linear probing gave fewer collisions for this data.");
    else
        note("Both methods gave the same number of collisions.");
}

// ===============================================================
// PART 2: BINARY SEARCH TREE
// ===============================================================
struct TNode {
    int key;
    TNode* left;
    TNode* right;
};

TNode* newNode(int k) {
    TNode* n = new TNode;
    n->key = k; n->left = nullptr; n->right = nullptr;
    return n;
}
TNode* bstInsert(TNode* root, int k) {
    if (root == nullptr) return newNode(k);
    if (k < root->key) root->left = bstInsert(root->left, k);
    else if (k > root->key) root->right = bstInsert(root->right, k);
    return root;
}
TNode* bstMin(TNode* root) {
    while (root && root->left) root = root->left;
    return root;
}
TNode* bstMax(TNode* root) {
    while (root && root->right) root = root->right;
    return root;
}
// standard deletion; two children -> inorder successor replaces the node
TNode* bstDelete(TNode* root, int k) {
    if (root == nullptr) return nullptr;
    if (k < root->key) root->left = bstDelete(root->left, k);
    else if (k > root->key) root->right = bstDelete(root->right, k);
    else {
        if (root->left == nullptr) {
            TNode* r = root->right; delete root; return r;
        } else if (root->right == nullptr) {
            TNode* l = root->left; delete root; return l;
        }
        TNode* succ = bstMin(root->right);
        root->key = succ->key;
        root->right = bstDelete(root->right, succ->key);
    }
    return root;
}
void inorder(TNode* r)   { if (r) { inorder(r->left); cout << r->key << "  "; inorder(r->right); } }
void preorder(TNode* r)  { if (r) { cout << r->key << "  "; preorder(r->left); preorder(r->right); } }
void postorder(TNode* r) { if (r) { postorder(r->left); postorder(r->right); cout << r->key << "  "; } }
int height(TNode* r) {            // edges; empty = -1, single node = 0
    if (r == nullptr) return -1;
    int lh = height(r->left), rh = height(r->right);
    return 1 + (lh > rh ? lh : rh);
}
// tree turned 90 degrees: right child on top, left child at the bottom
void printTree(TNode* r, int depth) {
    if (!r) return;
    printTree(r->right, depth + 1);
    cout << "      " << rep(' ', depth * 6) << (depth == 0 ? "[" : "") << r->key << (depth == 0 ? "]  <-- ROOT" : "") << "\n";
    printTree(r->left, depth + 1);
}
void childRows(TNode* r) {
    if (!r) return;
    cout << "  | " << fit(to_string(r->key), 5) << " | "
         << fit(r->left ? to_string(r->left->key) : "NULL", 5) << " | "
         << fit(r->right ? to_string(r->right->key) : "NULL", 5) << " |\n";
    childRows(r->left);
    childRows(r->right);
}
void childTable(TNode* r) {
    cout << "  +-------+-------+-------+\n";
    cout << "  | Node  | Left  | Right |\n";
    cout << "  +-------+-------+-------+\n";
    childRows(r);
    cout << "  +-------+-------+-------+\n";
}
bool bstSearch(TNode* r, int k) {
    cout << "  Path: ";
    while (r) {
        cout << r->key;
        if (k == r->key) { cout << "  (FOUND)\n"; return true; }
        cout << "  ->  ";
        r = (k < r->key) ? r->left : r->right;
    }
    cout << "NULL  (NOT FOUND)\n";
    return false;
}
void freeTree(TNode* r) {
    if (!r) return;
    freeTree(r->left); freeTree(r->right); delete r;
}

void part2() {
    title("PART 2  |  BINARY SEARCH TREE");
    int keys[10];
    step("Generate keys:  key_i = (" + to_string(RR) + " + 13 x i) mod 100");
    cout << "  +-----+--------------------+-------+\n";
    cout << "  |  i  | Calculation        | key_i |\n";
    cout << "  +-----+--------------------+-------+\n";
    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        string calc = "(" + to_string(RR) + " + " + to_string(13 * i) + ") mod 100";
        cout << "  | " << fit(to_string(i), 3) << " | " << fit(calc, 18) << " | " << fit(to_string(keys[i]), 5) << " |\n";
    }
    cout << "  +-----+--------------------+-------+\n";
    cout << "  Insertion order: ";
    for (int i = 0; i < 10; i++) cout << keys[i] << (i < 9 ? ", " : "\n");

    TNode* root = nullptr;
    for (int i = 0; i < 10; i++) root = bstInsert(root, keys[i]);

    step("BST structure  (turned sideways: bigger keys on top)");
    printTree(root, 0);
    step("Parent / child table");
    childTable(root);

    step("Traversals");
    cout << "  Inorder   : "; inorder(root);   cout << "\n";
    cout << "  Preorder  : "; preorder(root);  cout << "\n";
    cout << "  Postorder : "; postorder(root); cout << "\n";

    step("Height, smallest and largest");
    kvEdge();
    kvRow("Height", to_string(height(root)) + " (edges on the longest path)");
    kvRow("Smallest", to_string(bstMin(root)->key));
    kvRow("Largest", to_string(bstMax(root)->key));
    kvEdge();

    step("Search key_5 = " + to_string(keys[5]));
    bstSearch(root, keys[5]);

    step("Delete the root (key_0 = " + to_string(keys[0]) + ")");
    note("Root has two children -> its inorder successor " + to_string(bstMin(root->right)->key) + " replaces it.");
    root = bstDelete(root, keys[0]);
    step("Updated BST structure");
    printTree(root, 0);
    step("Updated parent / child table");
    childTable(root);
    cout << "\n  Inorder after deletion: "; inorder(root); cout << "\n";
    kvEdge();
    kvRow("New root", to_string(root->key));
    kvRow("Height", to_string(height(root)));
    kvEdge();
    freeTree(root);
}

// ===============================================================
// PART 3: GRAPH (adjacency list), BFS, DFS
// ===============================================================
const int V = 7;
// Vertex names (replace with YOUR 7 real locations)
const string LOC[V] = {
    "University of Haripur",         // 0
    "DHQ Hospital Haripur",          // 1
    "Haripur Bus Stand",             // 2
    "Haripur Main Bazaar",           // 3
    "Haripur Railway Station",       // 4
    "The World of Children College", // 5
    "Khanpur Dam"                    // 6
};
// Roads: u, v, distance in km.
// !!! SAMPLE DISTANCES - replace each one with the real Google Maps distance
// !!! (same travel mode for all, for example "Driving").
const int ROAD_COUNT = 13;
const int ROAD_U[ROAD_COUNT] = { 0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 4, 5 };
const int ROAD_V[ROAD_COUNT] = { 1, 2, 5, 4, 2, 3, 5, 3, 4, 4, 6, 6, 6 };
const double ROAD_W[ROAD_COUNT] = { 4.5, 6.2, 3.1, 7.8, 2.4, 3.0, 5.5, 1.2, 4.0, 3.6, 14.5, 12.0, 16.0 };

struct Edge {
    int to;
    double w;
    Edge* next;
};

class Graph {
    Edge* adj[V];
    int edges;

    // list is kept in alphabetical order of neighbour NAME
    void insertSorted(int u, int v, double w) {
        Edge* e = new Edge;
        e->to = v; e->w = w; e->next = nullptr;
        if (adj[u] == nullptr || LOC[v] < LOC[adj[u]->to]) {
            e->next = adj[u];
            adj[u] = e;
            return;
        }
        Edge* cur = adj[u];
        while (cur->next && LOC[cur->next->to] < LOC[v]) cur = cur->next;
        e->next = cur->next;
        cur->next = e;
    }
    void dfsRec(int u, bool visited[], int seq[], int& n) {
        visited[u] = true;
        seq[n++] = u;
        cout << "  " << n << ".  [" << u << "] " << LOC[u] << "\n";
        for (Edge* e = adj[u]; e; e = e->next)
            if (!visited[e->to]) dfsRec(e->to, visited, seq, n);
    }
public:
    Graph() : edges(0) { for (int i = 0; i < V; i++) adj[i] = nullptr; }
    ~Graph() {
        for (int i = 0; i < V; i++) {
            Edge* p = adj[i];
            while (p) { Edge* t = p; p = p->next; delete t; }
        }
    }
    Edge* head(int u) const { return adj[u]; }
    int edgeCount() const { return edges; }

    bool hasEdge(int u, int v) const {
        for (Edge* e = adj[u]; e; e = e->next) if (e->to == v) return true;
        return false;
    }
    double weight(int u, int v) const {
        for (Edge* e = adj[u]; e; e = e->next) if (e->to == v) return e->w;
        return -1;
    }
    bool addRoad(int u, int v, double w) {
        if (u == v || w <= 0 || hasEdge(u, v)) return false;   // no self loop / duplicate / non-positive
        insertSorted(u, v, w);
        insertSorted(v, u, w);                                  // bidirectional
        edges++;
        return true;
    }
    void displayAdjList() const {
        for (int i = 0; i < V; i++) {
            cout << "  [" << i << "] " << LOC[i] << "\n";
            for (Edge* e = adj[i]; e; e = e->next) {
                string name = "[" + to_string(e->to) + "] " + LOC[e->to] + " ";
                cout << "       |-- " << name << rep('.', 36 - (int)name.size()) << " " << km(e->w) << " km\n";
            }
        }
    }
    int reachableFrom(int s) const {            // helper to prove graph is connected
        bool vis[V];
        int q[V], f = 0, r = 0, cnt = 0;
        for (int i = 0; i < V; i++) vis[i] = false;
        vis[s] = true; q[r++] = s;
        while (f < r) {
            int u = q[f++]; cnt++;
            for (Edge* e = adj[u]; e; e = e->next)
                if (!vis[e->to]) { vis[e->to] = true; q[r++] = e->to; }
        }
        return cnt;
    }
    void bfs(int s) {
        bool vis[V];
        int q[V], f = 0, r = 0;
        for (int i = 0; i < V; i++) vis[i] = false;
        vis[s] = true; q[r++] = s;
        int order = 1;
        while (f < r) {
            int u = q[f++];
            cout << "  " << order++ << ".  [" << u << "] " << LOC[u] << "\n";
            for (Edge* e = adj[u]; e; e = e->next)
                if (!vis[e->to]) { vis[e->to] = true; q[r++] = e->to; }
        }
        cout << "  Order: ";
        for (int i = 0; i < r; i++) cout << q[i] << (i < r - 1 ? " -> " : "\n");
    }
    void dfs(int s) {
        bool vis[V];
        int seq[V], n = 0;
        for (int i = 0; i < V; i++) vis[i] = false;
        dfsRec(s, vis, seq, n);
        cout << "  Order: ";
        for (int i = 0; i < n; i++) cout << seq[i] << (i < n - 1 ? " -> " : "\n");
    }
};

void buildGraph(Graph& g) {
    for (int i = 0; i < ROAD_COUNT; i++) g.addRoad(ROAD_U[i], ROAD_V[i], ROAD_W[i]);
}

void part3() {
    title("PART 3  |  GRAPH, ADJACENCY LIST, BFS AND DFS");
    Graph g;
    buildGraph(g);
    note("Starting vertex = " + to_string(RR) + " mod 7 = " + to_string(START));
    note("Travel mode used for all distances: Driving (edit if you used another mode)");

    step("Vertices (locations)");
    cout << "  +--------+--------------------------------+\n";
    cout << "  | Vertex | Location                       |\n";
    cout << "  +--------+--------------------------------+\n";
    for (int i = 0; i < V; i++)
        cout << "  | " << fit(to_string(i), 6) << " | " << fit(LOC[i], 30) << " |\n";
    cout << "  +--------+--------------------------------+\n";

    step("Road connections (undirected, weight = km)");
    cout << "  +------+----------+----------+\n";
    cout << "  | Road | Between  | Distance |\n";
    cout << "  +------+----------+----------+\n";
    for (int i = 0; i < ROAD_COUNT; i++) {
        string between = to_string(ROAD_U[i]) + " <-> " + to_string(ROAD_V[i]);
        cout << "  | " << fit("R" + to_string(i + 1), 4) << " | " << fit(between, 8) << " | "
             << fit(km(ROAD_W[i]) + " km", 8) << " |\n";
    }
    cout << "  +------+----------+----------+\n";
    note("Roads stored = " + to_string(g.edgeCount()) + "   |   Connected graph: " +
         (g.reachableFrom(START) == V ? "YES" : "NO"));

    step("Adjacency list (neighbours in alphabetical order of name)");
    g.displayAdjList();

    step("BFS from vertex " + to_string(START));
    g.bfs(START);

    step("DFS from vertex " + to_string(START));
    g.dfs(START);
}

// ===============================================================
// PART 4: MIN-HEAP + DIJKSTRA
// ===============================================================
struct HeapItem {
    double dist;
    int vertex;
};

class MinHeap {
    HeapItem a[100];
    int size;
    int shown;            // how many heap operations were displayed
    bool trace;

    static bool less(const HeapItem& x, const HeapItem& y) {
        if (x.dist != y.dist) return x.dist < y.dist;
        return x.vertex < y.vertex;           // tie -> smaller vertex first
    }
    void swapItems(int i, int j) { HeapItem t = a[i]; a[i] = a[j]; a[j] = t; }
    void afterOp(const string& text) {
        if (trace && shown < 5) {
            shown++;
            cout << "\n  [Heap operation " << shown << "]  " << text << "\n";
            cout << "       "; display();
        }
    }
public:
    MinHeap(bool t = false) : size(0), shown(0), trace(t) {}
    bool isEmpty() const { return size == 0; }

    void insert(double d, int v) {
        int i = size++;
        a[i].dist = d; a[i].vertex = v;
        while (i > 0 && less(a[i], a[(i - 1) / 2])) {
            swapItems(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
        afterOp("insert (" + km(d) + ", vertex " + to_string(v) + ")");
    }
    HeapItem extractMin() {
        HeapItem top = a[0];
        a[0] = a[--size];
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, s = i;
            if (l < size && less(a[l], a[s])) s = l;
            if (r < size && less(a[r], a[s])) s = r;
            if (s == i) break;
            swapItems(i, s);
            i = s;
        }
        afterOp("extractMin -> (" + km(top.dist) + ", vertex " + to_string(top.vertex) + ")");
        return top;
    }
    void display() const {
        cout << "Heap array: [ ";
        for (int i = 0; i < size; i++)
            cout << "(" << km(a[i].dist) << ", v" << a[i].vertex << ") ";
        cout << "]\n";
    }
};

void part4() {
    title("PART 4  |  DIJKSTRA'S ALGORITHM WITH OWN MIN-HEAP");
    Graph g;
    buildGraph(g);

    const double INF = 1e9;
    double dist[V];
    int prev[V];
    for (int i = 0; i < V; i++) { dist[i] = INF; prev[i] = -1; }

    cout << "\n";
    kvEdge();
    kvRow("Start", to_string(START) + "  " + LOC[START]);
    kvRow("Goal", to_string(DEST) + "  " + LOC[DEST]);
    kvEdge();

    step("Internal heap array after the first five heap operations");
    MinHeap heap(true);
    dist[START] = 0;
    heap.insert(0, START);

    while (!heap.isEmpty()) {
        HeapItem cur = heap.extractMin();
        if (cur.dist > dist[cur.vertex]) continue;      // lazy deletion: old entry, ignore
        int u = cur.vertex;
        for (Edge* e = g.head(u); e; e = e->next) {
            double nd = dist[u] + e->w;
            if (nd < dist[e->to]) {
                dist[e->to] = nd;
                prev[e->to] = u;
                heap.insert(nd, e->to);                 // lazy insertion
            }
        }
    }

    step("Shortest distance from vertex " + to_string(START) + " to every location");
    cout << "  +--------+--------------------------------+----------+-------+\n";
    cout << "  | Vertex | Location                       | Distance | Prev  |\n";
    cout << "  +--------+--------------------------------+----------+-------+\n";
    for (int i = 0; i < V; i++) {
        cout << "  | " << fit(to_string(i), 6) << " | " << fit(LOC[i], 30) << " | "
             << fit(km(dist[i]) + " km", 8) << " | "
             << fit(prev[i] == -1 ? string("-") : to_string(prev[i]), 5) << " |\n";
    }
    cout << "  +--------+--------------------------------+----------+-------+\n";

    int path[V], len = 0;
    for (int v = DEST; v != -1; v = prev[v]) path[len++] = v;
    step("Shortest path " + to_string(START) + " -> " + to_string(DEST));
    for (int i = len - 1; i >= 0; i--) {
        cout << "     [" << path[i] << "] " << LOC[path[i]] << "\n";
        if (i > 0) cout << "       |  " << km(g.weight(path[i], path[i - 1])) << " km\n";
    }
    cout << "\n";
    kvEdge();
    kvRow("TOTAL", km(dist[DEST]) + " km");
    kvEdge();
}

// ===============================================================
// PART 5: TOPOLOGICAL SORT (Kahn) AND CYCLE DETECTION
// ===============================================================
const int C = 6;
const string COURSE[C] = {
    "Programming Fundamentals", "Object-Oriented Programming", "Data Structures",
    "Algorithms", "Database Systems", "Software Engineering"
};

// returns number of processed vertices; fills order[]
int kahn(int adj[C][C], int order[]) {
    int indeg[C];
    for (int j = 0; j < C; j++) {
        indeg[j] = 0;
        for (int i = 0; i < C; i++) indeg[j] += adj[i][j];
    }
    cout << "  +--------+------------------------------+----------+\n";
    cout << "  | Vertex | Course                       | Indegree |\n";
    cout << "  +--------+------------------------------+----------+\n";
    for (int i = 0; i < C; i++)
        cout << "  | " << fit(to_string(i), 6) << " | " << fit(COURSE[i], 28) << " | "
             << fit(to_string(indeg[i]), 8) << " |\n";
    cout << "  +--------+------------------------------+----------+\n";

    int q[C], f = 0, r = 0, processed = 0;
    for (int i = 0; i < C; i++) if (indeg[i] == 0) q[r++] = i;
    cout << "  [i] Vertices with indegree 0 (put in queue): ";
    for (int i = f; i < r; i++) cout << q[i] << " ";
    cout << "\n\n";
    while (f < r) {
        int u = q[f++];
        order[processed++] = u;
        cout << "  [-] Process " << u << "  " << COURSE[u] << "\n";
        for (int v = 0; v < C; v++) {
            if (adj[u][v]) {
                indeg[v]--;
                cout << "        indegree[" << v << "] -> " << indeg[v];
                if (indeg[v] == 0) { q[r++] = v; cout << "   (now 0, enqueue)"; }
                cout << "\n";
            }
        }
    }
    return processed;
}

void part5() {
    title("PART 5  |  TOPOLOGICAL SORT (KAHN) AND CYCLE DETECTION");
    int adj[C][C];
    for (int i = 0; i < C; i++) for (int j = 0; j < C; j++) adj[i][j] = 0;

    const int EDGES = 7;
    int eu[EDGES] = { 0, 0, 1, 2, 2, 3, 4 };
    int ev[EDGES] = { 1, 2, 2, 3, 4, 5, 5 };
    step("Dependencies  (A -> B means A must be completed before B)");
    for (int i = 0; i < EDGES; i++) {
        adj[eu[i]][ev[i]] = 1;
        cout << "  " << i + 1 << ".  " << COURSE[eu[i]] << "  ->  " << COURSE[ev[i]] << "\n";
    }

    int order[C];
    step("RUN 1: Kahn's algorithm on the original graph");
    int n = kahn(adj, order);
    if (n == C) {
        cout << "\n  [+] Valid topological ordering found:\n";
        for (int i = 0; i < n; i++) cout << "        " << i + 1 << ". " << COURSE[order[i]] << "\n";
    }

    step("CYCLE DETECTION");
    note("Existing edge:  " + COURSE[2] + " -> " + COURSE[3]);
    note("Adding reverse: " + COURSE[3] + " -> " + COURSE[2]);
    adj[3][2] = 1;
    step("RUN 2: Kahn's algorithm after adding the reverse edge");
    n = kahn(adj, order);
    cout << "\n";
    kvEdge();
    kvRow("Done", to_string(n) + " vertices processed");
    kvRow("Total", to_string(C) + " vertices");
    kvEdge();
    if (n < C) warn("CYCLE DETECTED! Processed < Total, so no valid ordering exists.");
    else good("No cycle. A valid ordering exists.");
}

// ===============================================================
// MENU
// ===============================================================
int main() {
    printBanner();
    cout << "\n";
    kvEdge();
    kvRow("RR", to_string(RR));
    kvRow("Hash m", to_string(M));
    kvRow("Start", to_string(START));
    kvRow("Goal", to_string(DEST));
    kvEdge();

    int choice = -1;
    string tmp;
    while (choice != 0) {
        cout << "\n";
        boxEdge('=');
        boxCenter("MAIN MENU");
        boxEdge('-');
        boxText("1.  Part 1 - Hash Table (chaining + linear probing)");
        boxText("2.  Part 2 - Binary Search Tree");
        boxText("3.  Part 3 - Graph, BFS and DFS");
        boxText("4.  Part 4 - Min-Heap + Dijkstra");
        boxText("5.  Part 5 - Topological Sort + Cycle Detection");
        boxText("6.  Run ALL parts");
        boxText("0.  Exit");
        boxEdge('=');
        cout << "  Enter your choice: ";
        if (!(cin >> choice)) break;
        getline(cin, tmp);                 // throw away the rest of the line

        switch (choice) {
            case 1: part1(); waitEnter(); break;
            case 2: part2(); waitEnter(); break;
            case 3: part3(); waitEnter(); break;
            case 4: part4(); waitEnter(); break;
            case 5: part5(); waitEnter(); break;
            case 6:
                part1(); waitEnter();
                part2(); waitEnter();
                part3(); waitEnter();
                part4(); waitEnter();
                part5(); waitEnter();
                break;
            case 0: cout << "\n  Goodbye, " << STUDENT_NAME << "!\n"; break;
            default: warn("Invalid choice, please try again.");
        }
    }
    return 0;
}
