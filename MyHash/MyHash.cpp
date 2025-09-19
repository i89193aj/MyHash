/*Oscar MyHash*/

#include <iostream>
#include <cstdlib>  // rand(), srand()
#include <ctime>    // time()
#include <random>   // C++11 亂數庫
#include <vector>   // std::vector
#include <numeric>  // std::iota
#include <map>      //std::map
#include <unordered_map>  //std::unordered_map
#include <thread>
#include <mutex>
#include"MyHash.h"
using namespace std;

DLL_API MyHash<int> hash_string;
DLL_API MyHash<int> hash_int;
enum LeetcodeExam {
    Leetcodexxx,

    None,
};

int main()
{
    //try case
    LeetcodeExam ExamEnum = Leetcodexxx;    //ChangeForExam
    //intput
    vector<int> vInput1 = { 7,13,11,10,1 };
    vector<int> vInput2 = { 7,13,11,10,1 };
    vector<vector<int>> vvInput1 = { {1,2} ,{2,3},{3,4},{1,3} };
    string strinput1 = "bab";
    string strinput2 = "xaabacxcabaaxcabaax";
    int iInput1 = 0; int iInput2 = 0;
    //output
    int Ans = 0; vector<int> AnsVector; string AnsStr = ""; bool Ansbool = false;

    #pragma region MyHash
    std::cout << "==== Hash Function Test ====" << std::endl;
    /*---- 泛型 hash 測試 (int / long) ----*/
    MyHash<int> hInt;
    MyHash<long> hLong;

    int a = 12345;
    long b = 9876543210;

    std::cout << "Generic hash for int " << a << " = " << hInt(a) << std::endl;
    std::cout << "Generic hash for long " << b << " = " << hLong(b) << std::endl;
    #pragma endregion

    #pragma region Rolling Hash
    std::cout << std::endl << "==== Rolling Hash Test ====" << std::endl;
    /*---- string hash 測試(區間測試) ----*/
    string s = "abcdef";
    MyHash<string> hStr(s);

    std::cout << "\nString hash for \"" << s << "\" = " << hStr(s) << std::endl;

    // 子字串 hash
    auto p1 = hStr.gethash(0, 2); // "abc"
    auto p2 = hStr.gethash(1, 3); // "bcd"
    auto p3 = hStr.gethash(0, 5); // "abcdef"

    std::cout << "Substring hash [0,2] = (" << p1.first << "," << p1.second << ")" << std::endl;
    std::cout << "Substring hash [1,3] = (" << p2.first << "," << p2.second << ")" << std::endl;
    std::cout << "Substring hash [0,5] = (" << p3.first << "," << p3.second << ")" << std::endl;


    /*---- 不同字串 hash ----*/
    string t = "abcdff";
    std::cout << "Hash for different string \"" << t << "\" = " << hStr(t) << std::endl;


    /*---- 不同 hash ----*/
    string tmp1, tmp2;
    thread t1([&] { for (int i = 0; i < 1e4; i++) tmp1 += "abcdefgh"; });
    thread t2([&] { for (int i = 0; i < 1e4; i++) tmp2 += "abcdefgh"; });
    t1.join(); t2.join();
    string s1 = tmp1 + tmp2;

    MyHash<string> hStr1(s1);

    // 取不同區間的 hash
    auto p5 = hStr1.gethash(0, s1.size() - 1); // "abcd"

    std::cout << "Hash of [0,n - 1] = (" << p5.first << "," << p5.second << ")" << std::endl;

    // 驗證 first 和 second 是否不同
    if (p5.first != p5.second)
        std::cout << "[0, n - 1] first != second (correct)" << std::endl;
    #pragma endregion

    #pragma region MyUnordered_map
    std::cout << std::endl << "==== MyUnordered_map Test ====" << std::endl;
    MyUnorderedmap<int, int> mp(5); // 初始 bucketcount = 5

    std::cout << "===== Insert 測試 =====" << std::endl;
    mp.insert(1, 10);
    mp.insert(2, 20);
    mp.insert(3, 30);
    std::cout << "mp[1] = " << mp[1] << std::endl;  // 10
    std::cout << "mp[2] = " << mp[2] << std::endl;  // 20
    std::cout << "mp[3] = " << mp[3] << std::endl;  // 30

    std::cout << "===== operator[] 測試 =====" << std::endl;
    mp[4] = 40;  // 自動新增
    mp[2] = 200; // 修改既有
    std::cout << "mp[4] = " << mp[4] << std::endl;  // 40
    std::cout << "mp[2] = " << mp[2] << std::endl;  // 200

    std::cout << "===== 碰撞測試 =====" << std::endl;
    // 假設 bucketcount=5，6 跟 1 都會落在同一個桶子 (hash = key % 5)
    mp.insert(6, 60);
    std::cout << "mp[6] = " << mp[6] << std::endl;  // 60
    std::cout << "mp[1] = " << mp[1] << std::endl;  // 10 (確認不會覆蓋)

    std::cout << "===== Erase & count 測試 =====" << std::endl;
    mp.erase(2);
    std::cout << "是否還在mp[2]? " << (mp.count(2) ? "Yes" : "No") << std::endl;
    std::cout << "刪除 key=2 後，再查 mp[2] = " << mp[2] << std::endl;  // operator[] 會新建 = 0

    std::cout << "===== Rehash 測試 =====" << std::endl;
    for (int i = 10; i < 50; i += 5) {
        mp.insert(i, i * 10);
    }
    std::cout << "插入大量數據後，查 mp[25] = " << mp[25] << std::endl; // 250
    std::cout << "插入大量數據後，查 mp[45] = " << mp[45] << std::endl; // 450

    std::cout << "===== elements_count 檢查 =====" << std::endl;
    // 應該要跟實際插入的元素數一致
    std::cout << "目前元素數: " << mp.size() << std::endl;
    std::cout << "Finish Test!" << std::endl << std::endl;

    #pragma endregion

    return 0;
}


#pragma region MyHash
#pragma region Hash of digit
template<typename T>
MyHash<T>::MyHash() = default;
template<typename T>
size_t MyHash<T>::operator()(const T& val) {
    // 泛型 hash 實作
    return static_cast<size_t>(val);
}
template<typename T>
MyHash<T>::~MyHash() {
    std::cout << "MyHash is desturcted!" << std::endl;
}
#pragma endregion


#pragma region Rolling Hash
MyHash<string>::MyHash() = default;
MyHash<string>::MyHash(const std::string& _val) :H1(_val.size() + 1), H2(_val.size() + 1), POW1(_val.size() + 1), POW2(_val.size() + 1) {
    int n = _val.length();
    for (int i = 0; i < primes.size(); i++) {
        if (n <= limit[i]) {
            Base = primes[i];
            break;
        }
    }
    //vector<int> H1, H2, POW1, POW2;
    for (int i = 0; i < n; i++) {
        H1[i + 1] = (H1[i] * Base + (_val[i] - 'a' + 1)) % mod1;
        H2[i + 1] = (H2[i] * Base + (_val[i] - 'a' + 1)) % mod2;
        POW1[i + 1] = (POW1[i] * Base) % mod1;
        POW2[i + 1] = (POW2[i] * Base) % mod2;
    }
}

pair<long long, long long> MyHash<string>::gethash(int start, int end) {
    ll first = (H1[end + 1] - H1[start] * POW1[end - start + 1] % mod1 + mod1) % mod1;
    ll second = (H2[end + 1] - H2[start] * POW2[end - start + 1] % mod2 + mod2) % mod2;
    return { first,second };
}

size_t MyHash<string>::operator() (const string& s) {
    int n = s.size();
    ll B = 31, H = 0, P = 1, M = 1e9 + 7;
    for (int i = 0; i < primes.size(); i++) {
        if (n <= limit[i]) {
            B = primes[i];
            break;
        }
    }

    for (char c : s) {
        H = (H * B + (c - 'a' + 1)) % M;
        P = (P * B) % M;
    }
    return H;
}


// 帶參數建構式，初始化指標並設置初始值
MyHash<string>::~MyHash() {
    std::cout << "MyHash<string> is destruct!" << std::endl;
}

#pragma endregion



#pragma region MyUnordered_map
template<class KEY, class T>
MyUnorderedmap<KEY, T>::MyUnorderedmap(size_t size) :bucketcount(size) {
    table.resize(bucketcount);
};

template<class KEY, class T>
inline size_t MyUnorderedmap<KEY, T>::hash(KEY key) {
    ll k = (ll)key;
    return (k % bucketcount + bucketcount) % bucketcount;//有可能key 是負數，所以轉成正數
}

template<class KEY, class T>
inline typename MyUnorderedmap<KEY, T>::Node* MyUnorderedmap<KEY,T>::findNode(KEY key) {
    size_t idx = hash(key);
    for (Node& node : table[idx]) {
        if (node.key == key)
            return &node;
    }
    return nullptr;
}

template<class KEY, class T>
void MyUnorderedmap<KEY,T>::reshash() {
    bucketcount = findnextprimes(bucketcount * 2);
    std::vector<std::list<Node>> newbuckets(bucketcount);
    for (list<Node>& list : table) {
        for (Node& node : list) {
            size_t idx = hash(node.key);
            newbuckets[idx].emplace_back(move(node));
        }
    }
    table = move(newbuckets);
}

template<class KEY, class T>
long long MyUnorderedmap<KEY,T>::findnextprimes(ll num) {
    if (num % 2 == 0) num = num + 1;
    while (!MyUnorderedmap<KEY,T>::isPrimes(num)) {
        num += 2;
    }
    return num;
}

template<class KEY, class T>
bool MyUnorderedmap<KEY,T>::isPrimes(ll num) {
    if (num <= 1) return false;   // 0,1 不是質數
    if (num <= 3) return true;    // 2,3 是質數
    if (num % 2 == 0 || num % 3 == 0) return false;
    //所有 大於等於 5 質數 都可以表示成：6k ± 1 (k >= 1)
    for (ll i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

template<class KEY, class T>
void MyUnorderedmap<KEY,T>::insert(KEY key, T val) {
    size_t idx = hash(key);

    Node* node = findNode(key);
    if (node) {
        node->val = val;
        return;
    }

    table[idx].push_back(Node(key, val));
    //等等這裡寫碰撞解決
    elements_count++;
    if ((double)elements_count / bucketcount > load_factor) {
        reshash();
    }
}

template<class KEY, class T>
void MyUnorderedmap<KEY,T>::erase(KEY key) {
    size_t idx = hash(key);
    auto it = std::find_if(table[idx].begin(), table[idx].end(),
        [key](Node& node) { return node.key == key; });
    if (it != table[idx].end()) {
        table[idx].erase(it);
        elements_count--;
    }
}

template<class KEY, class T>
T& MyUnorderedmap<KEY,T>::operator[](KEY key) {
    size_t idx = hash(key);
    Node* node = findNode(key);
    if (node) return node->val;

    table[idx].emplace_back(key, 0);
    elements_count++;
    return table[idx].back().val;
}

template<class KEY, class T>
size_t MyUnorderedmap<KEY, T>::size() const { return elements_count; }

template<class KEY, class T>
size_t MyUnorderedmap<KEY, T>::count(KEY key) {
    return findNode(key) ? 1 : 0;
}

#pragma endregion

#pragma endregion




