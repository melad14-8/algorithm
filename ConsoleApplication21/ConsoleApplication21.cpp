

#include <iostream>     // للإدخال والإخراج (cin, cout)
#include <vector>       // لاستخدام الحاوية vector (مصفوفة ديناميكية)
#include <algorithm>    // خوارزميات جاهزة مثل sort, binary_search, min, max
#include <chrono>       // لقياس الزمن الفعلي لتنفيذ الخوارزميات
#include <iomanip>      // لتنسيق الإخراج مثل setprecision و setw
#include <string>       // للتعامل مع النصوص (string)
#include <climits>      // يحتوي على ثوابت مثل INT_MAX و INT_MIN
#include <unordered_map>// لاستخدام الخرائط غير المرتبة (Hash Map)
#include <queue>        // لاستخدام Queue و Priority Queue
#include <set>          // لاستخدام Set (قيم فريدة ومرتبة)
#include <cmath>        // دوال رياضية مثل sqrt, pow, abs
#include <numeric>      // عمليات رقمية مثل accumulate و gcd
#include <stack>        // لاستخدام Stack (LIFO)
#include <functional>   // لاستخدام الدوال الجاهزة مثل function و lambda

using namespace std;           // لتجنب كتابة std:: قبل كل عنصر
using namespace std::chrono;   // لاستخدام أدوات الوقت مباشرة (high_resolution_clock)


// ===============================================
// هيكل بيانات: عقدة القائمة المترابطة
// Linked List Node Structure
// ===============================================
struct ListNode {
    int val;           // القيمة المخزنة
    ListNode* next;    // مؤشر للعقدة التالية
    ListNode(int x) : val(x), next(nullptr) {}
};

// ===============================================
// 1. القاسم المشترك الأكبر (GCD) والعودية
// Greatest Common Divisor & Recursion
// ===============================================
class GreatestCommonDivisor {
public:
    // خوارزمية إقليدس التكرارية
    // O(log min(a,b))
    int euclideanAlgorithm(int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;    // الباقي من القسمة
            a = temp;
        }
        return a;
    }

    // خوارزمية إقليدس العودية
    // O(log min(a,b))
    int recursiveGCD(int a, int b) {
        if (b == 0) return a;  // حالة الأساس
        return recursiveGCD(b, a % b);  // الاستدعاء العودي
    }

    // خوارزمية الطرح المتتالي
    // O(max(a,b))
    int consecutiveIntegerCheckingAlgorithm(int a, int b) {
        while (a != b) {
            if (a > b) a -= b;
            else b -= a;
        }
        return a;
    }
};

// ===============================================
// 2. أمثلة على العودية
// Recursion Examples
// ===============================================
class RecursionExamples {
public:
    // مجموع الأعداد من 1 إلى n
    // O(n)
    int sumN(int n) {
        if (n <= 0) return 0;           // حالة الأساس
        return n + sumN(n - 1);         // العودية
    }

    // حساب المضروب (Factorial)
    // O(n)
    long long factorial(int n) {
        if (n <= 1) return 1;           // حالة الأساس
        return n * factorial(n - 1);    // العودية
    }

    // فيبوناتشي بالطريقة البسيطة (بطيئة جداً)
    // O(2^n) - غير فعّالة
    long long fibNaive(int n) {
        if (n <= 0) return 0;
        if (n == 1) return 1;
        return fibNaive(n - 1) + fibNaive(n - 2);
    }

    // عد عقد القائمة المترابطة
    // O(n)
    int countNodes(ListNode* head) {
        if (!head) return 0;                    // قائمة فارغة
        return 1 + countNodes(head->next);      // عد العقدة الحالية + الباقي
    }

    // طباعة القائمة بالعكس
    // O(n)
    void printReverse(ListNode* head) {
        if (!head) return;              // حالة الأساس
        printReverse(head->next);       // اطبع الباقي أولاً
        cout << head->val << " ";       // ثم اطبع العقدة الحالية
    }

    // البحث الثنائي العودي
    // O(log n)
    bool binarySearchRec(const vector<int>& arr, int left, int right, int target) {
        if (left > right) return false;             // لم يتم إيجاد العنصر
        int mid = left + (right - left) / 2;        // المنتصف
        if (arr[mid] == target) return true;        // وجدنا العنصر
        if (arr[mid] > target)
            return binarySearchRec(arr, left, mid - 1, target);   // ابحث في النصف الأيسر
        else
            return binarySearchRec(arr, mid + 1, right, target);  // ابحث في النصف الأيمن
    }
};

// ===============================================
// 3. استراتيجية فرق تسد
// Divide and Conquer Strategy
// ===============================================
class DivideAndConquerStrategy {
public:
    // ترتيب الإدراج
    // O(n²) في المتوسط والأسوأ، O(n) في الأفضل
    void insertionSort(vector<int>& arr) {
        for (size_t i = 1; i < arr.size(); ++i) {
            int key = arr[i];
            int j = i - 1;
            // أدرج key في مكانه الصحيح
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    // البحث الثنائي التكراري
    // O(log n)
    bool binarySearch(const vector<int>& arr, int target) {
        int l = 0, r = arr.size() - 1;
        while (l <= r) {
            int m = l + (r - l) / 2;        // تجنب الفيضان
            if (arr[m] == target) return true;
            if (arr[m] < target) l = m + 1; // ابحث في النصف الأيمن
            else r = m - 1;                 // ابحث في النصف الأيسر
        }
        return false;
    }

    // ترتيب الدمج
    // O(n log n) في جميع الحالات
    void mergeSort(vector<int>& arr) {
        if (arr.size() > 1) {
            int mid = arr.size() / 2;
            // قسّم المصفوفة لنصفين
            vector<int> L(arr.begin(), arr.begin() + mid);
            vector<int> R(arr.begin() + mid, arr.end());
            // رتّب كل نصف
            mergeSort(L);
            mergeSort(R);
            // ادمج النصفين المرتبين
            merge(arr, L, R);
        }
    }

    // دمج مصفوفتين مرتبتين
    void merge(vector<int>& arr, const vector<int>& L, const vector<int>& R) {
        size_t i = 0, j = 0, k = 0;
        // دمج العناصر حسب الترتيب
        while (i < L.size() && j < R.size())
            arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
        // نسخ العناصر المتبقية
        while (i < L.size()) arr[k++] = L[i++];
        while (j < R.size()) arr[k++] = R[j++];
    }

    // الترتيب السريع
    // O(n log n) متوسط، O(n²) أسوأ حالة
    void quickSort(vector<int>& arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);  // مكان المحور
            quickSort(arr, low, pi - 1);         // رتّب النصف الأيسر
            quickSort(arr, pi + 1, high);        // رتّب النصف الأيمن
        }
    }

    // تقسيم المصفوفة حول المحور
    int partition(vector<int>& arr, int low, int high) {
        int pivot = arr[high];  // اختر المحور (آخر عنصر)
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                swap(arr[++i], arr[j]);  // ضع العناصر الأصغر على اليسار
            }
        }
        swap(arr[i + 1], arr[high]);     // ضع المحور في مكانه
        return i + 1;
    }

    // ترتيب Shell (القفز من الأسفل للأعلى)
    // O(n²) أسوأ حالة، أفضل عملياً من الإدراج
    void bottomUpJump(vector<int>& arr) {
        // ابدأ بفجوة كبيرة ثم قلّلها
        for (int gap = arr.size() / 2; gap > 0; gap /= 2) {
            for (size_t i = gap; i < arr.size(); ++i) {
                int temp = arr[i];
                int j;
                // ترتيب الإدراج بفجوة محددة
                for (j = i; j >= gap && arr[j - gap] > temp; j -= gap)
                    arr[j] = arr[j - gap];
                arr[j] = temp;
            }
        }
    }

    // مسألة إيجاد أصغر وأكبر عنصر
    // O(n) - أفضل من البحث المنفصل
    pair<int, int> findMinMax(const vector<int>& arr, int low, int high) {
        // حالة عنصر واحد
        if (low == high)
            return { arr[low], arr[low] };
        // حالة عنصرين
        if (high == low + 1) {
            if (arr[low] < arr[high])
                return { arr[low], arr[high] };
            else
                return { arr[high], arr[low] };
        }
        // قسّم المصفوفة وابحث في كل نصف
        int mid = (low + high) / 2;
        auto left = findMinMax(arr, low, mid);
        auto right = findMinMax(arr, mid + 1, high);
        return { min(left.first, right.first), max(left.second, right.second) };
    }

    // البحث بالاستيفاء (للبيانات المنتظمة)
    // O(log log n) في الأفضل، O(n) في الأسوأ
    bool interpolationSearch(const vector<int>& arr, int target) {
        if (arr.empty()) return false;
        int low = 0, high = arr.size() - 1;
        while (low <= high && target >= arr[low] && target <= arr[high]) {
            if (low == high) {
                return arr[low] == target;
            }
            // حساب الموقع المتوقع بناءً على القيمة
            int pos = low + ((double)(high - low) / (arr[high] - arr[low])) * (target - arr[low]);
            if (arr[pos] == target) return true;
            if (arr[pos] < target) low = pos + 1;
            else high = pos - 1;
        }
        return false;
    }

    // البحث بالقفز
    // O(√n)
    bool jumpSearch(const vector<int>& arr, int target) {
        int n = arr.size();
        if (n == 0) return false;
        int step = (int)sqrt(n);  // حجم القفزة
        int prev = 0;
        // اقفز حتى تجد كتلة تحتوي على العنصر
        while (arr[min(step, n) - 1] < target) {
            prev = step;
            step += (int)sqrt(n);
            if (prev >= n) return false;
        }
        // بحث خطي في الكتلة
        while (arr[prev] < target) {
            prev++;
            if (prev == min(step, n)) return false;
        }
        return (arr[prev] == target);
    }

    // البحث الأسي
    // O(log n)
    bool exponentialSearch(const vector<int>& arr, int target) {
        if (arr.empty()) return false;
        if (arr[0] == target) return true;
        int n = arr.size();
        int bound = 1;
        // ضاعف الحد حتى تتجاوز العنصر
        while (bound < n && arr[bound] <= target)
            bound *= 2;
        // بحث ثنائي في النطاق المحدد
        return binarySearchInRange(arr, target, bound / 2, min(bound, n - 1));
    }

private:
    // بحث ثنائي في نطاق محدد
    bool binarySearchInRange(const vector<int>& arr, int target, int l, int r) {
        while (l <= r) {
            int m = l + (r - l) / 2;
            if (arr[m] == target) return true;
            if (arr[m] < target) l = m + 1;
            else r = m - 1;
        }
        return false;
    }
};

// ===============================================
// 4. تقنيات الخوارزميات الجشعة
// Greedy Algorithms Technique
// ===============================================
class GreedyAlgorithmsTechnique {
public:
    // مسألة العملات (طريقة جشعة)
    // O(n) حيث n عدد أنواع العملات
    int countingCoinsProblem(const vector<int>& coins, int amount) {
        int count = 0, rem = amount;
        for (int c : coins) {
            count += rem / c;  // عدد العملات من هذا النوع
            rem %= c;          // الباقي
        }
        return rem == 0 ? count : -1;  // إذا بقي شيء، فشلت
    }

    // خوارزمية Dijkstra لأقصر مسار
    // O(V²) في هذا التنفيذ
    void dijkstraAlgorithm(const vector<vector<int>>& graph, int V, int src) {
        vector<int> dist(V, INT_MAX);      // المسافات
        vector<bool> visited(V, false);    // العقد المزارة
        dist[src] = 0;                     // المسافة للمصدر = 0

        for (int count = 0; count < V - 1; ++count) {
            // اختر العقدة الأقرب غير المزارة
            int u = minDistance(dist, visited, V);
            if (u == -1) break;
            visited[u] = true;

            // حدّث المسافات للجيران
            for (int v = 0; v < V; ++v) {
                if (!visited[v] && graph[u][v] && dist[u] != INT_MAX
                    && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }

        // اطبع النتائج
        cout << "\n--- Dijkstra Results (from node " << src << ") ---\n";
        for (int i = 0; i < V; ++i)
            cout << "To node " << i << ": " << (dist[i] == INT_MAX ? "INF" : to_string(dist[i])) << "\n";
    }

    // إيجاد العقدة ذات أقل مسافة
    static int minDistance(const vector<int>& dist, const vector<bool>& visited, int V) {
        int min = INT_MAX, min_index = -1;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && dist[v] <= min) {
                min = dist[v];
                min_index = v;
            }
        }
        return min_index;
    }

    // حقيبة الظهر الكسرية
    // O(n log n) للترتيب
    double fractionalKnapsack(vector<pair<int, int>> items, int capacity) {
        // احسب نسبة القيمة/الوزن
        vector<pair<double, pair<int, int>>> ratio;
        for (auto& item : items)
            ratio.push_back({ (double)item.first / item.second, item });

        // رتّب حسب النسبة (الأعلى أولاً)
        sort(ratio.rbegin(), ratio.rend());

        double totalValue = 0.0;
        for (auto& r : ratio) {
            if (capacity >= r.second.second) {
                // خذ العنصر كاملاً
                totalValue += r.second.first;
                capacity -= r.second.second;
            }
            else {
                // خذ جزء من العنصر
                totalValue += r.first * capacity;
                break;
            }
        }
        return totalValue;
    }

    // جدولة المهام
    // O(n² log n)
    int jobScheduling(vector<int> profits, vector<int> deadlines) {
        int n = profits.size();
        vector<int> job(n);
        iota(job.begin(), job.end(), 0);  // [0, 1, 2, ..., n-1]

        // رتّب المهام حسب الربح (الأعلى أولاً)
        sort(job.begin(), job.end(), [&](int i, int j) {
            return profits[i] > profits[j];
            });

        int maxDeadline = *max_element(deadlines.begin(), deadlines.end());
        vector<bool> slot(maxDeadline + 1, false);  // الفترات الزمنية
        int totalProfit = 0;

        // جدول كل مهمة في أحدث فترة ممكنة
        for (int i = 0; i < n; ++i) {
            for (int t = min(maxDeadline, deadlines[job[i]]); t >= 1; --t) {
                if (!slot[t]) {
                    slot[t] = true;
                    totalProfit += profits[job[i]];
                    break;
                }
            }
        }
        return totalProfit;
    }

    // هيكل بيانات للحافة
    struct Edge { int u, v, w; };
    static bool edgeCmp(const Edge& a, const Edge& b) { return a.w < b.w; }

    // إيجاد الجذر (Union-Find)
    int find(vector<int>& parent, int x) {
        if (parent[x] != x)
            parent[x] = find(parent, parent[x]);  // ضغط المسار
        return parent[x];
    }

    // دمج مجموعتين
    void unite(vector<int>& parent, vector<int>& rank, int x, int y) {
        x = find(parent, x);
        y = find(parent, y);
        if (rank[x] < rank[y]) parent[x] = y;
        else if (rank[x] > rank[y]) parent[y] = x;
        else {
            parent[y] = x;
            rank[x]++;
        }
    }

    // خوارزمية Kruskal للشجرة الممتدة الصغرى
    // O(E log E)
    int kruskalMST(int V, vector<Edge> edges) {
        sort(edges.begin(), edges.end(), edgeCmp);  // رتّب الحواف حسب الوزن
        vector<int> parent(V), rank(V, 0);
        for (int i = 0; i < V; ++i) parent[i] = i;

        int total = 0, count = 0;
        for (auto& e : edges) {
            if (count == V - 1) break;  // وجدنا V-1 حافة
            int x = find(parent, e.u);
            int y = find(parent, e.v);
            if (x != y) {  // لا تشكل دورة
                total += e.w;
                unite(parent, rank, x, y);
                count++;
            }
        }
        return total;
    }

    // خوارزمية Prim للشجرة الممتدة الصغرى
    // O(V²)
    int primMST(vector<vector<int>>& graph, int V) {
        vector<int> key(V, INT_MAX);       // أقل وزن لكل عقدة
        vector<bool> inMST(V, false);      // هل في الشجرة؟
        key[0] = 0;
        int totalWeight = 0;

        for (int count = 0; count < V; ++count) {
            // اختر العقدة بأقل مفتاح
            int u = -1;
            for (int i = 0; i < V; ++i)
                if (!inMST[i] && (u == -1 || key[i] < key[u]))
                    u = i;

            if (key[u] == INT_MAX) break;
            inMST[u] = true;
            totalWeight += key[u];

            // حدّث مفاتيح الجيران
            for (int v = 0; v < V; ++v)
                if (graph[u][v] && !inMST[v] && graph[u][v] < key[v])
                    key[v] = graph[u][v];
        }
        return totalWeight;
    }

    // نمط الدمج الأمثل
    // O(n log n)
    int optimalMergePattern(vector<int> files) {
        // استخدم أولوية صغرى (Min Heap)
        priority_queue<int, vector<int>, greater<int>> pq(files.begin(), files.end());
        int total = 0;

        while (pq.size() > 1) {
            int a = pq.top(); pq.pop();
            int b = pq.top(); pq.pop();
            int merged = a + b;
            total += merged;  // تكلفة الدمج
            pq.push(merged);
        }
        return total;
    }

    // هيكل بيانات لشجرة Huffman
    struct HuffmanNode {
        char ch;
        int freq;
        HuffmanNode* left, * right;
        HuffmanNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
        bool operator>(const HuffmanNode& other) const { return freq > other.freq; }
    };

    // بناء شجرة Huffman
    // O(n log n)
    void buildHuffmanTree(const unordered_map<char, int>& freqMap) {
        auto cmp = [](HuffmanNode* a, HuffmanNode* b) { return a->freq > b->freq; };
        priority_queue<HuffmanNode*, vector<HuffmanNode*>, decltype(cmp)> pq(cmp);

        // أضف كل حرف كعقدة
        for (auto& p : freqMap)
            pq.push(new HuffmanNode(p.first, p.second));

        // ابنِ الشجرة بدمج أصغر عقدتين
        while (pq.size() > 1) {
            auto left = pq.top(); pq.pop();
            auto right = pq.top(); pq.pop();
            auto merged = new HuffmanNode('\0', left->freq + right->freq);
            merged->left = left;
            merged->right = right;
            pq.push(merged);
        }

        cout << "\nHuffman Codes:\n";
        if (!pq.empty())
            printHuffmanCodes(pq.top());
    }

    // البحث بالعمق (DFS)
    // O(V + E)
    void dfsTraversal(const vector<vector<int>>& adj, int V, int start) {
        vector<bool> visited(V, false);
        cout << "DFS from " << start << ": ";
        dfsUtil(start, visited, adj);
        cout << "\n";
    }

    // البحث بالعرض (BFS)
    // O(V + E)
    void bfsTraversal(const vector<vector<int>>& adj, int V, int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(start);
        visited[start] = true;
        cout << "BFS from " << start << ": ";

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";

            // أضف جميع الجيران غير المزارين
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << "\n";
    }

private:
    // طباعة رموز Huffman
    void printHuffmanCodes(HuffmanNode* root, string str = "") {
        if (!root) return;
        if (root->ch != '\0') {  // عقدة ورقة
            cout << root->ch << ": " << str << "\n";
            return;
        }
        printHuffmanCodes(root->left, str + "0");
        printHuffmanCodes(root->right, str + "1");
    }

    // DFS مساعد
    void dfsUtil(int v, vector<bool>& visited, const vector<vector<int>>& adj) {
        visited[v] = true;
        cout << v << " ";
        for (int u : adj[v])
            if (!visited[u])
                dfsUtil(u, visited, adj);
    }
};

// ===============================================
// 5. تقنيات القوة الغاشمة
// Brute Force Algorithms Technique
// ===============================================
class BruteForceAlgorithmsTechnique {
public:
    // ترتيب الاختيار
    // O(n²)
    void selectionSort(vector<int>& arr) {
        for (size_t i = 0; i < arr.size() - 1; ++i) {
            size_t minIdx = i;
            // ابحث عن أصغر عنصر في الباقي
            for (size_t j = i + 1; j < arr.size(); ++j)
                if (arr[j] < arr[minIdx])
                    minIdx = j;
            swap(arr[i], arr[minIdx]);
        }
    }

    // ترتيب الفقاعة
    // O(n²)
    void bubbleSort(vector<int>& arr) {
        for (size_t i = 0; i < arr.size() - 1; ++i)
            for (size_t j = 0; j < arr.size() - i - 1; ++j)
                if (arr[j] > arr[j + 1])
                    swap(arr[j], arr[j + 1]);
    }

    // البحث التسلسلي
    // O(n)
    bool sequentialSearch(const vector<int>& arr, int target) {
        for (int x : arr)
            if (x == target)
                return true;
        return false;
    }

    // مطابقة النصوص بالقوة الغاشمة
    // O(n * m) حيث n طول النص و m طول النمط
    bool bruteForceStringMatching(const string& text, const string& pattern) {
        if (pattern.empty()) return true;

        // جرب كل موقع محتمل
        for (size_t i = 0; i <= text.size() - pattern.size(); ++i) {
            size_t j = 0;
            // قارن النمط مع النص
            for (; j < pattern.size(); ++j)
                if (text[i + j] != pattern[j])
                    break;
            if (j == pattern.size())
                return true;
        }
        return false;
    }

    // أقرب زوج نقاط في المستوى
    // O(n²)
    double closestPair(const vector<pair<double, double>>& points) {
        double minDist = DBL_MAX;
        int n = points.size();

        // جرب كل زوج ممكن
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                double dx = points[i].first - points[j].first;
                double dy = points[i].second - points[j].second;
                double dist = sqrt(dx * dx + dy * dy);
                if (dist < minDist)
                    minDist = dist;
            }
        return minDist;
    }

    // توليد جميع السلاسل الثنائية بطول n
    // O(2^n)
    vector<string> generateBinaryStrings(int n) {
        if (n == 0) return { "" };
        vector<string> prev = generateBinaryStrings(n - 1);
        vector<string> result;
        // أضف 0 و 1 لكل سلسلة سابقة
        for (string s : prev) {
            result.push_back(s + "0");
            result.push_back(s + "1");
        }
        return result;
    }

    // البحث عن قائمة فرعية في قائمة رئيسية
    // O(n * m)
    bool sublistSearch(ListNode* mainList, ListNode* sublist) {
        if (!sublist) return true;  // قائمة فرعية فارغة
        ListNode* ptr = mainList;

        // جرب كل موقع في القائمة الرئيسية
        while (ptr) {
            if (areIdentical(ptr, sublist))
                return true;
            ptr = ptr->next;
        }
        return false;
    }

private:
    // تحقق من تطابق قائمتين
    bool areIdentical(ListNode* a, ListNode* b) {
        while (a && b) {
            if (a->val != b->val)
                return false;
            a = a->next;
            b = b->next;
        }
        return b == nullptr;  // القائمة الفرعية انتهت
    }
};

// ===============================================
// 6. تقنية البرمجة الديناميكية
// Dynamic Programming Technique
// ===============================================
class DynamicProgrammingTechnique {
private:
    unordered_map<int, long long> memo;  // للحفظ (Memoization)

public:
    // فيبوناتشي من الأعلى للأسفل (Top-Down)
    // O(n) مع الحفظ
    long long fibTopDown(int n) {
        if (n <= 1) return n;
        if (memo.count(n)) return memo[n];  // نتيجة محفوظة
        return memo[n] = fibTopDown(n - 1) + fibTopDown(n - 2);
    }

    // فيبوناتشي من الأسفل للأعلى (Bottom-Up)
    // O(n) زمن، O(1) ذاكرة
    long long fibBottomUp(int n) {
        if (n <= 1) return n;
        long long a = 0, b = 1;
        for (int i = 2; i <= n; ++i) {
            long long c = a + b;
            a = b;
            b = c;
        }
        return b;
    }

    // مسألة العملات (أقل عدد عملات)
    // O(amount * coins.size())
    int makeChange(const vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);  // تهيئة بقيمة كبيرة
        dp[0] = 0;  // صفر عملة لمبلغ صفر

        // احسب لكل مبلغ
        for (int a = 1; a <= amount; ++a)
            for (int c : coins)
                if (c <= a)
                    dp[a] = min(dp[a], dp[a - c] + 1);

        return dp[amount] > amount ? -1 : dp[amount];
    }

    // مسألة العملات مع تتبع العملات المستخدمة
    // O(amount * coins.size())
    vector<int> makeChangeWithCoins(const vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        vector<int> parent(amount + 1, -1);  // لتتبع الحل
        dp[0] = 0;

        for (int a = 1; a <= amount; ++a)
            for (int c : coins)
                if (c <= a && dp[a - c] + 1 < dp[a]) {
                    dp[a] = dp[a - c] + 1;
                    parent[a] = c;  // احفظ العملة المستخدمة
                }

        if (dp[amount] > amount) return {};  // لا يوجد حل

        // استرجع العملات المستخدمة
        vector<int> result;
        for (int a = amount; a > 0; a -= parent[a])
            result.push_back(parent[a]);
        return result;
    }
};

// ===============================================
// وظيفة قياس الوقت
// Timing Utility Function
// ===============================================
void Time(high_resolution_clock::time_point start) {
    auto end = high_resolution_clock::now();
    auto us = duration_cast<microseconds>(end - start).count();
    cout << "\n⏱️ Execution Time: " << us << " microseconds\n";
}

// ===============================================
// القائمة الرئيسية والتشغيل
// Main Menu & Execution
// ===============================================
int main() {
    cout << "🚀 Welcome to the Comprehensive Algorithm Demonstrator!\n";
    char choice;

    // إنشاء كائنات من كل فئة
    GreatestCommonDivisor gcd;
    RecursionExamples rec;
    DivideAndConquerStrategy divide;
    GreedyAlgorithmsTechnique greedy;
    BruteForceAlgorithmsTechnique brute;
    DynamicProgrammingTechnique dp;

    // رسم بياني نموذجي 5x5 لخوارزميات Dijkstra/Prim
    vector<vector<int>> graph5x5 = {
        {0, 2, 4, 0, 0},
        {2, 0, 1, 5, 0},
        {4, 1, 0, 3, 0},
        {0, 5, 3, 0, 1},
        {0, 0, 0, 1, 0}
    };

    // حواف نموذجية لخوارزمية Kruskal
    vector<GreedyAlgorithmsTechnique::Edge> kruskalEdges = {
        {0,1,2},{0,2,4},{1,2,1},{1,3,5},{2,3,3},{3,4,1}
    };

    do {
        // ============ القائمة الرئيسية ============
        cout << "\n" << string(50, '=') << "\n";
        cout << "           ALGORITHM MENU\n";
        cout << string(50, '=') << "\n";
        cout << "1. Recursion & GCD\n";
        cout << "2. Divide & Conquer\n";
        cout << "3. Greedy Algorithms\n";
        cout << "4. Brute Force\n";
        cout << "5. Dynamic Programming\n";
        cout << "6. Graph & Special Algorithms\n";
        cout << "Q. Quit\n";
        cout << "Choose category: ";
        cin >> choice;
        choice = toupper(choice);

        if (choice == 'Q') break;

        // ============ 1. العودية والقاسم المشترك ============
        if (choice == '1') {
            cout << "\n[1] Recursion & GCD\n";
            cout << "A. Euclidean (Iterative)\n";
            cout << "B. Recursive GCD\n";
            cout << "C. Sum 1..N\n";
            cout << "D. Factorial\n";
            cout << "E. Fibonacci (Naive Recursion)\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            auto start = high_resolution_clock::now();

            if (choice == 'A' || choice == 'B') {
                int a, b;
                cout << "Enter two integers: ";
                cin >> a >> b;
                if (choice == 'A')
                    cout << "GCD (Iterative): " << gcd.euclideanAlgorithm(a, b) << "\n";
                else
                    cout << "GCD (Recursive): " << gcd.recursiveGCD(a, b) << "\n";
            }
            else if (choice == 'C') {
                int n;
                cout << "Enter n: ";
                cin >> n;
                cout << "Sum(1.." << n << ") = " << rec.sumN(n) << "\n";
            }
            else if (choice == 'D') {
                int n;
                cout << "Enter n: ";
                cin >> n;
                cout << n << "! = " << rec.factorial(n) << "\n";
            }
            else if (choice == 'E') {
                int n;
                cout << "Enter n: ";
                cin >> n;
                if (n > 40)
                    cout << "⚠️ Warning: Naive Fibonacci is very slow for n > 40!\n";
                cout << "Fib(" << n << ") = " << rec.fibNaive(n) << "\n";
            }
            Time(start);
        }

        // ============ 2. فرق تسد ============
        else if (choice == '2') {
            cout << "\n[2] Divide & Conquer\n";
            cout << "A. Insertion Sort\n";
            cout << "B. Binary Search\n";
            cout << "C. Merge Sort\n";
            cout << "D. Quick Sort\n";
            cout << "E. Shell Sort\n";
            cout << "F. Max-Min Problem\n";
            cout << "G. Interpolation Search\n";
            cout << "H. Jump Search\n";
            cout << "I. Exponential Search\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            vector<int> arr;
            int n, t;
            cout << "Enter array size: ";
            cin >> n;
            arr.resize(n);
            cout << "Enter " << n << " integers: ";
            for (int& x : arr) cin >> x;

            // للبحث: تأكد من أن المصفوفة مرتبة
            if (choice == 'G' || choice == 'H' || choice == 'I') {
                vector<int> sortedArr = arr;
                sort(sortedArr.begin(), sortedArr.end());
                cout << "Note: Array sorted for search: ";
                for (int x : sortedArr) cout << x << " ";
                cout << "\n";
                arr = sortedArr;
            }

            auto start = high_resolution_clock::now();

            if (choice == 'A') {
                divide.insertionSort(arr);
            }
            else if (choice == 'B') {
                cout << "Enter target: ";
                cin >> t;
                cout << (divide.binarySearch(arr, t) ? "✅ Found!\n" : "❌ Not found.\n");
                Time(start);
                continue;
            }
            else if (choice == 'C') {
                divide.mergeSort(arr);
            }
            else if (choice == 'D') {
                divide.quickSort(arr, 0, arr.size() - 1);
            }
            else if (choice == 'E') {
                divide.bottomUpJump(arr);
            }
            else if (choice == 'F') {
                auto mm = divide.findMinMax(arr, 0, arr.size() - 1);
                cout << "Min = " << mm.first << ", Max = " << mm.second << "\n";
                Time(start);
                continue;
            }
            else if (choice == 'G') {
                cout << "Enter target: ";
                cin >> t;
                cout << (divide.interpolationSearch(arr, t) ? "✅ Found!\n" : "❌ Not found.\n");
                Time(start);
                continue;
            }
            else if (choice == 'H') {
                cout << "Enter target: ";
                cin >> t;
                cout << (divide.jumpSearch(arr, t) ? "✅ Found!\n" : "❌ Not found.\n");
                Time(start);
                continue;
            }
            else if (choice == 'I') {
                cout << "Enter target: ";
                cin >> t;
                cout << (divide.exponentialSearch(arr, t) ? "✅ Found!\n" : "❌ Not found.\n");
                Time(start);
                continue;
            }

            // اطبع المصفوفة المرتبة
            cout << "Sorted array: ";
            for (int x : arr) cout << x << " ";
            cout << "\n";
            Time(start);
        }

        // ============ 3. الخوارزميات الجشعة ============
        else if (choice == '3') {
            cout << "\n[3] Greedy Algorithms\n";
            cout << "A. Coin Change (Greedy)\n";
            cout << "B. Dijkstra's Shortest Path\n";
            cout << "C. Fractional Knapsack\n";
            cout << "D. Job Scheduling\n";
            cout << "E. Prim's MST\n";
            cout << "F. Kruskal's MST\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            auto start = high_resolution_clock::now();

            if (choice == 'A') {
                int amt;
                cout << "Enter amount: ";
                cin >> amt;
                vector<int> coins = { 25,10,5,1 };
                int res = greedy.countingCoinsProblem(coins, amt);
                if (res == -1)
                    cout << "❌ Cannot make exact change with given coins.\n";
                else
                    cout << "✅ Minimum coins needed: " << res << "\n";
            }
            else if (choice == 'B') {
                int s;
                cout << "Enter source node (0–4): ";
                cin >> s;
                if (s < 0 || s >= 5)
                    cout << "⚠️ Invalid node!\n";
                else
                    greedy.dijkstraAlgorithm(graph5x5, 5, s);
            }
            else if (choice == 'C') {
                // عناصر نموذجية: (قيمة, وزن)
                vector<pair<int, int>> items = { {40,10},{30,6},{6,2} };
                double val = greedy.fractionalKnapsack(items, 17);
                cout << "✅ Maximum value in knapsack: " << fixed << setprecision(2) << val << "\n";
            }
            else if (choice == 'D') {
                vector<int> p = { 3,5,20,18,1,6,30 };
                vector<int> d = { 1,3,4,3,2,1,2 };
                cout << "✅ Maximum profit: " << greedy.jobScheduling(p, d) << "\n";
            }
            else if (choice == 'E') {
                cout << "✅ Prim's MST total weight: " << greedy.primMST(graph5x5, 5) << "\n";
            }
            else if (choice == 'F') {
                cout << "✅ Kruskal's MST total weight: " << greedy.kruskalMST(5, kruskalEdges) << "\n";
            }
            Time(start);
        }

        // ============ 4. القوة الغاشمة ============
        else if (choice == '4') {
            cout << "\n[4] Brute Force\n";
            cout << "A. Selection Sort\n";
            cout << "B. Bubble Sort\n";
            cout << "C. Linear Search\n";
            cout << "D. String Matching\n";
            cout << "E. Closest Pair (2D)\n";
            cout << "F. Generate Binary Strings\n";
            cout << "G. Sublist Search\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            auto start = high_resolution_clock::now();

            if (choice == 'A' || choice == 'B') {
                vector<int> arr;
                int n;
                cout << "Enter size: ";
                cin >> n;
                arr.resize(n);
                cout << "Enter elements: ";
                for (int& x : arr) cin >> x;

                if (choice == 'A')
                    brute.selectionSort(arr);
                else
                    brute.bubbleSort(arr);

                cout << "Result: ";
                for (int x : arr) cout << x << " ";
                cout << "\n";
            }
            else if (choice == 'C') {
                vector<int> arr;
                int n, t;
                cout << "Enter size: ";
                cin >> n;
                arr.resize(n);
                cout << "Enter elements: ";
                for (int& x : arr) cin >> x;
                cout << "Enter target: ";
                cin >> t;
                cout << (brute.sequentialSearch(arr, t) ? "✅ Found!\n" : "❌ Not found.\n");
            }
            else if (choice == 'D') {
                string txt, pat;
                cin.ignore();
                cout << "Enter text: ";
                getline(cin, txt);
                cout << "Enter pattern: ";
                getline(cin, pat);
                cout << (brute.bruteForceStringMatching(txt, pat) ? "✅ Pattern found!\n" : "❌ Pattern not found.\n");
            }
            else if (choice == 'E') {
                // نقاط نموذجية
                vector<pair<double, double>> pts = { {0,0},{1,1},{2,2},{5,5} };
                cout << "✅ Closest pair distance: " << fixed << setprecision(3) << brute.closestPair(pts) << "\n";
            }
            else if (choice == 'F') {
                int n;
                cout << "Enter n: ";
                cin >> n;
                if (n > 20) {
                    cout << "⚠️ Warning: Output may be huge for n > 20!\n";
                }
                auto strs = brute.generateBinaryStrings(n);
                cout << "Binary strings of length " << n << ":\n";
                for (size_t i = 0; i < strs.size(); ++i) {
                    cout << strs[i] << " ";
                    if ((i + 1) % 8 == 0) cout << "\n";
                }
                cout << "\nTotal: " << strs.size() << " strings.\n";
            }
            else if (choice == 'G') {
                // قوائم نموذجية للاختبار
                ListNode* mainList = new ListNode(1);
                mainList->next = new ListNode(2);
                mainList->next->next = new ListNode(3);
                mainList->next->next->next = new ListNode(4);

                ListNode* sublist = new ListNode(2);
                sublist->next = new ListNode(3);

                cout << (brute.sublistSearch(mainList, sublist) ? "✅ Sublist found!\n" : "❌ Not found.\n");
            }
            Time(start);
        }

        // ============ 5. البرمجة الديناميكية ============
        else if (choice == '5') {
            cout << "\n[5] Dynamic Programming\n";
            cout << "A. Fibonacci (Top-Down Memoization)\n";
            cout << "B. Fibonacci (Bottom-Up)\n";
            cout << "C. Coin Change (DP - Minimum Coins)\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            auto start = high_resolution_clock::now();

            if (choice == 'A' || choice == 'B') {
                int n;
                cout << "Enter n: ";
                cin >> n;
                if (choice == 'A')
                    cout << "Fib(" << n << ") [Top-Down] = " << dp.fibTopDown(n) << "\n";
                else
                    cout << "Fib(" << n << ") [Bottom-Up] = " << dp.fibBottomUp(n) << "\n";
            }
            else if (choice == 'C') {
                int amt;
                cout << "Enter amount: ";
                cin >> amt;
                vector<int> coins = { 1,4,6 };
                int minCoins = dp.makeChange(coins, amt);

                if (minCoins == -1) {
                    cout << "❌ Cannot make change for " << amt << " with coins {1,4,6}.\n";
                }
                else {
                    cout << "✅ Minimum coins needed: " << minCoins << "\n";
                    auto used = dp.makeChangeWithCoins(coins, amt);
                    cout << "Coins used: ";
                    for (int c : used) cout << c << " ";
                    cout << "\n";
                }
            }
            Time(start);
        }

        // ============ 6. خوارزميات الرسوم البيانية والخاصة ============
        else if (choice == '6') {
            cout << "\n[6] Graph & Special Algorithms\n";
            cout << "A. DFS Traversal\n";
            cout << "B. BFS Traversal\n";
            cout << "C. Huffman Coding\n";
            cout << "D. Optimal Merge Pattern\n";
            cout << "E. Sublist Search (Linked List)\n";
            cout << "Select: ";
            cin >> choice;
            choice = toupper(choice);

            auto start = high_resolution_clock::now();

            if (choice == 'A' || choice == 'B') {
                // قائمة جوار لرسم بياني بـ 5 عقد
                vector<vector<int>> adj5 = { {1,2}, {0,2,3}, {0,1,3}, {1,2,4}, {3} };
                int node;
                cout << "Enter start node (0-4): ";
                cin >> node;

                if (node < 0 || node >= 5)
                    cout << "⚠️ Invalid node!\n";
                else if (choice == 'A')
                    greedy.dfsTraversal(adj5, 5, node);
                else
                    greedy.bfsTraversal(adj5, 5, node);
            }
            else if (choice == 'C') {
                // ترددات نموذجية للأحرف
                unordered_map<char, int> freq = {
                    {'a',5}, {'b',9}, {'c',12},
                    {'d',13}, {'e',16}, {'f',45}
                };
                greedy.buildHuffmanTree(freq);
            }
            else if (choice == 'D') {
                // ملفات نموذجية للدمج
                vector<int> files = { 10, 20, 30, 40 };
                cout << "✅ Total optimal merge cost: " << greedy.optimalMergePattern(files) << "\n";
            }
            else if (choice == 'E') {
                // قوائم نموذجية
                ListNode* mainList = new ListNode(10);
                mainList->next = new ListNode(20);
                mainList->next->next = new ListNode(30);
                mainList->next->next->next = new ListNode(40);

                ListNode* sublist = new ListNode(20);
                sublist->next = new ListNode(30);

                cout << (brute.sublistSearch(mainList, sublist) ? "✅ Sublist found in main list!\n" : "❌ Not found.\n");
            }
            Time(start);
        }

        // ============ خيار غير صحيح ============
        else {
            cout << "❌ Invalid option. Please try again.\n";
        }

    } while (true);

    cout << "\n✨ Thank you for using the Algorithm Demonstrator! Goodbye! ✨\n";
    return 0;
}

