#pragma once

#define Build_DLL

#ifdef Build_DLL 
#define DLL_API _declspec(dllexport)
#else 
#define DLL_API _declspec(dllimport)
#endif // BuildDLL _declspec(DLLExport)

#include <string>
#include <iostream>
#include <vector>       // 璝Θ跑计ノ std::vector
#include <map>          // 璝Τ std::map 跑计
#include <unordered_map>// 璝Τ std::unordered_map 跑计


template<typename T>
class MyHash {
private:
    struct Node {
        int key, val;
        Node(int _key, int _val) :key(_key), val(_val) {}
    };
    typedef long long ll;
public:
    // 箇砞篶Α
    MyHash();
    //眔计hash
    size_t operator() (const T& val);

    ~MyHash();
};

#pragma region Roll Hash
template<>
class MyHash<std::string> {
    typedef long long ll;
    std::vector<int> primes = { 31,131,1009 };
    std::vector<int> limit = { 50,1000,100000 };
    ll Base = 31;
    ll mod1 = 1e9 + 7, mod2 = 1e9 + 9;
    std::vector<ll> H1, H2, POW1, POW2;

public:
    MyHash();
    MyHash(const std::string& _val);
    //眔﹃ぃ跋丁hashEx"abcd" [abc] ㎝ [bcd]
    std::pair<ll, ll> gethash(int start, int end);
    //眔ぃ﹃hash
    size_t operator() (const std::string& s);

    ~MyHash();
};

#pragma endregion

template<class KEY, class T>
class MyUnorderedmap {
    struct Node {
        KEY key;
        T val;
        Node(KEY _key, T _val) :key(_key), val(_val) {};
    };

    typedef long long ll;
    ll bucketcount = 11, elements_count = 0;
    double load_factor = 0.75; //bucketcount ┯更 计秖 (Τㄇ穦舼Τㄇぃ穦┮ぃ穦 1 竚)
    std::vector<std::list<Node>> table;

    inline size_t hash(KEY key);

    inline Node* findNode(KEY key);

    void reshash();

    ll findnextprimes(ll num);

    bool isPrimes(ll num);
public:
    MyUnorderedmap(size_t size = 11);

    void insert(KEY key, T val);

    void erase(KEY key);

    T& operator[](KEY key);

    size_t size() const;

    size_t count(KEY key);
};





extern DLL_API MyHash<int>;
extern DLL_API MyHash<std::string>;
